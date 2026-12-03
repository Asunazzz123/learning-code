#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <MetalPerformanceShaders/MetalPerformanceShaders.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <vector>

// Keep the shaders with the host so the HTML can export one runnable file.
static const char *shaderSource = R"MSL(
#include <metal_stdlib>
using namespace metal;

struct Params {
    uint M, N, K, lda, ldb, ldc, transposeB;
    float alpha, beta;
};

kernel void sgemm_naive(device const float *A [[buffer(0)]],
                        device const float *B [[buffer(1)]],
                        device float *C [[buffer(2)]],
                        constant Params &p [[buffer(3)]],
                        uint2 gid [[thread_position_in_grid]]) {
    uint row = gid.y, col = gid.x;
    if (row >= p.M || col >= p.N) return;
    float sum = 0;
    for (uint k = 0; k < p.K; ++k) {
        uint b = p.transposeB ? col * p.ldb + k : k * p.ldb + col;
        sum = fma(A[row * p.lda + k], B[b], sum);
    }
    uint c = row * p.ldc + col;
    C[c] = p.alpha * sum + (p.beta == 0 ? 0.f : p.beta * C[c]);
}

constant uint T = 16;
kernel void sgemm_tiled(device const float *A [[buffer(0)]],
                        device const float *B [[buffer(1)]],
                        device float *C [[buffer(2)]],
                        constant Params &p [[buffer(3)]],
                        uint2 group [[threadgroup_position_in_grid]],
                        uint2 tid [[thread_position_in_threadgroup]]) {
    threadgroup float tileA[T][T], tileB[T][T];
    uint row = group.y * T + tid.y, col = group.x * T + tid.x;
    float sum = 0;
    for (uint base = 0; base < p.K; base += T) {
        uint ka = base + tid.x, kb = base + tid.y;
        tileA[tid.y][tid.x] = row < p.M && ka < p.K ? A[row * p.lda + ka] : 0.f;
        uint b = p.transposeB ? col * p.ldb + kb : kb * p.ldb + col;
        tileB[tid.y][tid.x] = kb < p.K && col < p.N ? B[b] : 0.f;
        threadgroup_barrier(mem_flags::mem_threadgroup);
        for (uint k = 0; k < T; ++k)
            sum = fma(tileA[tid.y][k], tileB[k][tid.x], sum);
        threadgroup_barrier(mem_flags::mem_threadgroup);
    }
    if (row < p.M && col < p.N) {
        uint c = row * p.ldc + col;
        C[c] = p.alpha * sum + (p.beta == 0 ? 0.f : p.beta * C[c]);
    }
}
)MSL";

using Pipeline = id<MTLComputePipelineState>;
constexpr NSUInteger tileSize = 16;  // Matches T in the shader.
struct Params {
    uint32_t M, N, K, lda, ldb, ldc, transposeB;
    float alpha, beta;
};
static_assert(sizeof(Params) == 36);

static std::runtime_error failure(NSString *message) {
    return std::runtime_error(message ? message.UTF8String : "Metal operation failed");
}

struct Matrix {
    id<MTLBuffer> buffer;
    MPSMatrix *view;
    uint32_t stride;
    float *values() const { return static_cast<float *>(buffer.contents); }
    float &at(uint32_t row, uint32_t col) const { return values()[row * stride + col]; }
};

static Matrix makeMatrix(id<MTLDevice> device, uint32_t rows, uint32_t cols) {
    NSUInteger pitch = [MPSMatrixDescriptor rowBytesFromColumns:cols dataType:MPSDataTypeFloat32];
    auto *desc = [MPSMatrixDescriptor matrixDescriptorWithDimensions:rows columns:cols
                                                            rowBytes:pitch dataType:MPSDataTypeFloat32];
    id<MTLBuffer> buffer = [device newBufferWithLength:rows * pitch options:MTLResourceStorageModeShared];
    if (!buffer) throw failure(@"Could not allocate matrix storage");
    auto *view = [[MPSMatrix alloc] initWithBuffer:buffer descriptor:desc];
    if (!view) throw failure(@"Could not create the MPS matrix view");
    std::memset(buffer.contents, 0, buffer.length);
    return {buffer, view, static_cast<uint32_t>(pitch / sizeof(float))};
}

static Pipeline makePipeline(id<MTLDevice> device, id<MTLLibrary> library, NSString *name) {
    NSError *error = nil;
    id<MTLFunction> fn = [library newFunctionWithName:name];
    if (!fn) throw failure(name);
    Pipeline pipeline = [device newComputePipelineStateWithFunction:fn error:&error];
    if (!pipeline) throw failure(error.localizedDescription);
    if (tileSize * tileSize > pipeline.maxTotalThreadsPerThreadgroup ||
        pipeline.staticThreadgroupMemoryLength > device.maxThreadgroupMemoryLength)
        throw failure(@"The 16 x 16 teaching configuration exceeds device limits");
    return pipeline;
}

enum class Method { naive, tiled, mps };
static const Method methods[] = {Method::naive, Method::tiled, Method::mps};
static const char *methodName(Method m) {
    switch (m) {
        case Method::naive: return "Metal naive";
        case Method::tiled: return "Metal tiled";
        case Method::mps:   return "MPS";
    }
}

struct GPU {
    id<MTLDevice> device;
    id<MTLCommandQueue> queue;
    Pipeline naive, tiled;
};

static double execute(const GPU &gpu, Method method, const Params &p,
                      const Matrix &a, const Matrix &b, const Matrix &c,
                      MPSMatrixMultiplication *multiply) {
    @autoreleasepool {
        id<MTLCommandBuffer> command = [gpu.queue commandBuffer];
        if (!command) throw failure(@"Could not create a command buffer");
        if (method == Method::mps) {
            [multiply encodeToCommandBuffer:command leftMatrix:a.view rightMatrix:b.view resultMatrix:c.view];
        } else {
            id<MTLComputeCommandEncoder> encoder = [command computeCommandEncoder];
            if (!encoder) throw failure(@"Could not create a compute encoder");
            [encoder setComputePipelineState:(method == Method::naive ? gpu.naive : gpu.tiled)];
            [encoder setBuffer:a.buffer offset:0 atIndex:0];
            [encoder setBuffer:b.buffer offset:0 atIndex:1];
            [encoder setBuffer:c.buffer offset:0 atIndex:2];
            [encoder setBytes:&p length:sizeof(p) atIndex:3];
            MTLSize threads = MTLSizeMake(tileSize, tileSize, 1);
            MTLSize groups = MTLSizeMake((p.N + tileSize - 1) / tileSize, (p.M + tileSize - 1) / tileSize, 1);
            [encoder dispatchThreadgroups:groups threadsPerThreadgroup:threads];
            [encoder endEncoding];
        }
        [command commit];
        [command waitUntilCompleted];
        if (command.status != MTLCommandBufferStatusCompleted) throw failure(command.error.localizedDescription);
        return (command.GPUEndTime - command.GPUStartTime) * 1000.0;
    }
}

static void runCase(const GPU &gpu, uint32_t M, uint32_t N, uint32_t K,
                    bool transposeB, float alpha, float beta, bool timed = false) {
    Matrix a = makeMatrix(gpu.device, M, K);
    Matrix b = makeMatrix(gpu.device, transposeB ? N : K, transposeB ? K : N);
    Matrix c = makeMatrix(gpu.device, M, N);
    Params p{M,N,K,a.stride,b.stride,c.stride,transposeB,alpha,beta};
    auto *multiply = [[MPSMatrixMultiplication alloc] initWithDevice:gpu.device
                        transposeLeft:NO transposeRight:transposeB
                        resultRows:M resultColumns:N interiorColumns:K alpha:alpha beta:beta];
    if (!multiply) throw failure(@"Could not create the MPS multiplication kernel");
    for (uint32_t i = 0; i < M; ++i)
        for (uint32_t k = 0; k < K; ++k)
            a.at(i,k) = (int((i * 13 + k * 7) % 29) - 14) / 11.f;
    for (uint32_t j = 0; j < N; ++j)
        for (uint32_t k = 0; k < K; ++k) {
            float value = (int((k * 11 + j * 5) % 31) - 15) / 13.f;
            if (transposeB) b.at(j,k) = value;
            else b.at(k,j) = value;
        }
    std::vector<float> initial(M * N);
    std::vector<double> reference(M * N);
    for (uint32_t i = 0; i < M; ++i) {
        for (uint32_t j = 0; j < N; ++j) {
            double sum = 0;
            for (uint32_t k = 0; k < K; ++k)
                sum += double(a.at(i,k)) * (transposeB ? b.at(j,k) : b.at(k,j));
            initial[i*N+j] = (int((i + 3*j) % 9) - 4) / 7.f;
            reference[i*N+j] = alpha * sum + beta * initial[i*N+j];
        }
    }
    std::printf("M=%u N=%u K=%u  %s  alpha=%.5g beta=%.5g  stride(A/B/C)=%u/%u/%u\n",
                M,N,K,transposeB ? "NT" : "NN",alpha,beta,a.stride,b.stride,c.stride);
    for (Method method : methods) {
        for (uint32_t i = 0; i < M; ++i)
            std::copy_n(initial.data() + i*N, N, c.values() + i*c.stride);
        execute(gpu, method, p, a, b, c, multiply);
        double worst = 0;
        for (uint32_t i = 0; i < M; ++i) {
            for (uint32_t j = 0; j < N; ++j) {
                double expected = reference[i*N+j];
                double error = std::abs(c.at(i,j) - expected);
                if (!std::isfinite(error) || error > 1e-4 + 1e-4 * std::abs(expected)) {
                    std::fprintf(stderr, "%s C[%u,%u] got %.8g, expected %.8g\n",
                                 methodName(method), i,j,c.at(i,j),expected);
                    throw failure(@"GPU result differs from the CPU reference");
                }
                worst = std::max(worst, error);
            }
        }
        std::printf("  %-12s PASS  max|error|=%.3g", methodName(method), worst);
        if (timed) {  // This case uses beta=0 so each dispatch overwrites its output.
            for (int rep = 0; rep < 5; ++rep) execute(gpu, method, p, a, b, c, multiply);
            std::vector<double> times;
            for (int rep = 0; rep < 15; ++rep) times.push_back(execute(gpu, method, p, a, b, c, multiply));
            std::sort(times.begin(), times.end());
            double ms = times[times.size() / 2];
            if (!(ms > 0)) throw failure(@"GPU timestamps unavailable");
            std::printf("  median %.4f ms  %.1f GFLOP/s", ms, 2.0*M*N*K/(ms*1e6));
        }
        std::puts("");
    }
}

int main(int argc, char **argv) {
    @autoreleasepool {
        try {
            if (argc > 2 || (argc == 2 && std::strcmp(argv[1], "--bench") != 0)) {
                std::fprintf(stderr, "Usage: %s [--bench]\n", argv[0]);
                return 2;
            }
            GPU gpu{};
            gpu.device = MTLCreateSystemDefaultDevice();
            if (!gpu.device || !MPSSupportsMTLDevice(gpu.device)) throw failure(@"A Metal GPU with MPS support is required");
            gpu.queue = [gpu.device newCommandQueue];
            if (!gpu.queue) throw failure(@"Could not create a command queue");
            NSError *error = nil;
            NSString *source = [NSString stringWithUTF8String:shaderSource];
            id<MTLLibrary> library = [gpu.device newLibraryWithSource:source options:nil error:&error];
            if (!library) throw failure(error.localizedDescription);
            gpu.naive = makePipeline(gpu.device, library, @"sgemm_naive");
            gpu.tiled = makePipeline(gpu.device, library, @"sgemm_tiled");
            std::printf("%s  SIMD width=%lu  tile=%lux%lu\n", gpu.device.name.UTF8String,
                        (unsigned long)gpu.tiled.threadExecutionWidth, (unsigned long)tileSize, (unsigned long)tileSize);
            runCase(gpu, 3, 5, 4, false, 1, 0);
            runCase(gpu, 16, 32, 16, false, 1, 0);
            runCase(gpu, 19, 21, 17, false, 0.5f, 1);
            runCase(gpu, 19, 21, 17, true, 1.f/std::sqrt(17.f), 0);
            if (argc == 2) runCase(gpu, 512, 512, 512, false, 1, 0, true);
        } catch (const std::exception &e) {
            std::fprintf(stderr, "%s\n", e.what());
            return 1;
        }
    }
    return 0;
}
