#include "../include/gemm_cuda.h"

using namespace nvcuda;

/*
    @brief  
    分线程计算不同组的矩阵乘法


    @details

    @param[in] A 输入的乘数矩阵A
    @param[in] B 输入的乘数矩阵B
    @param[out] S 输出的结果矩阵 S
*/
__global__ void kernel(
    int n,
    const float* __restrict__ A,
    const float* __restrict__ B,
    float* __restrict__ S
){
    constexpr int Br = 128;
    constexpr int Bc = 128;
    constexpr int Bk = 128;
    constexpr int thread_per_dim = 16;
    

    const 
}




