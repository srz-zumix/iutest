//======================================================================
//-----------------------------------------------------------------------
/**
 * @file        cuda_kernel_smoke.cu
 * @brief       CUDA kernel smoke test
 *
 * @author      t.shirayanagi
 * @par         copyright
 * Copyright (C) 2026, Takazumi Shirayanagi\n
 * This software is released under the new BSD License,
 * see LICENSE
*/
//-----------------------------------------------------------------------
//======================================================================

#include "iutest.hpp"

#include <cuda_runtime.h>
#include <memory>

namespace {

__global__ void WriteValue(int* value)
{
    *value = 42;
}

IUTEST(CudaKernelSmoke, WritesValue)
{
    int* device_value = NULL;
    cudaError_t status = cudaMalloc(reinterpret_cast<void**>(&device_value), sizeof(int));
    IUTEST_ASSERT_EQ(cudaSuccess, status) << "cudaMalloc: " << cudaGetErrorString(status);
    std::unique_ptr<int, decltype(&cudaFree)> allocation(device_value, &cudaFree);

    WriteValue<<<1, 1>>>(device_value);
    status = cudaGetLastError();
    IUTEST_ASSERT_EQ(cudaSuccess, status) << "kernel launch: " << cudaGetErrorString(status);
    status = cudaDeviceSynchronize();
    IUTEST_ASSERT_EQ(cudaSuccess, status) << "cudaDeviceSynchronize: " << cudaGetErrorString(status);

    int actual = 0;
    status = cudaMemcpy(&actual, device_value, sizeof(actual), cudaMemcpyDeviceToHost);
    IUTEST_ASSERT_EQ(cudaSuccess, status) << "cudaMemcpy: " << cudaGetErrorString(status);
    status = cudaFree(allocation.release());
    IUTEST_EXPECT_EQ(cudaSuccess, status) << "cudaFree: " << cudaGetErrorString(status);
    IUTEST_EXPECT_EQ(42, actual);
}

}  // namespace

int main(int argc, char** argv)
{
    IUTEST_INIT(&argc, argv);
    return IUTEST_RUN_ALL_TESTS();
}
