#include "cuda_runtime.h"
#include "device_launch_parameters.h"

#include <iostream>

__global__ void vectorAdd(int *a, int *b, int *c)
{
    int i = threadIdx.x;
    i = blockIdx.x;

    c[i] = a[i] + b[i];
}

int main()
{
    int a[] = { 1,2,3 };
    int b[] = { 4,5,6 };
    int c[sizeof(a) / sizeof(int)] = { 0 };

    int *cudaA = nullptr;
    int *cudaB = nullptr;
    int *cudaC = nullptr;

    cudaMalloc(&cudaA, sizeof(a));
    cudaMalloc(&cudaB, sizeof(b));
    cudaMalloc(&cudaC, sizeof(c));

    cudaMemcpy(cudaA, a, sizeof(a), cudaMemcpyHostToDevice);
    cudaMemcpy(cudaB, b, sizeof(b), cudaMemcpyHostToDevice);

    vectorAdd<<<sizeof(a) / sizeof(int), 1>>>(cudaA, cudaB, cudaC);

    cudaMemcpy(c, cudaC, sizeof(c), cudaMemcpyDeviceToHost);

    for (int i = 0; i < sizeof(c) / sizeof(int); i++)
        std::cout << c[i] << std::endl;
    return 0;
}
