#ifndef GEMM_H
#define GEMM_H

#include<stdio.h>
#include<cuda.h>
#include<cuda_runtime.h>
#include<cuda_pipeline.h>
#include<cuda/pipeline>


#define CHECK(call) \
    do { \
        cudaError_t err = call; \
        if (err != cudaSuccess) { \
            printf("CUDA error %s:%d: %s\n", __FILE__, __LINE__, cudaGetErrorString(err)); \
            exit(1); \
        } \
    } while (0) 



struct Timer{
    // time probe: start and end time
    cudaEvent_t start;
    cudaEvent_t end;
    Timer(){
        CHECK(cudaEventCreate(&start));
        CHECK(cudaEventCreate(&end));
    }

    ~Timer(){
        CHECK(cudaEventDestroy(start));
        CHECK(cudaEventDestroy(end));
    }  
    
    void start(){
        CHECK(cudaEventRecord(start));
    }
    void end(){
        CHECK(cudaEventRecord(end));
        CHECK(cudaEventSynchronize(end));
    }



};

#endif


