/**
 * @file Chapter_5_Kernels_cuda.cc
 * @brief 第五章: CUDA Kernels — kernel 定义、启动与执行模型
 *
 * 本章核心概念:
 * ┌──────────────────────────────────────────────────────────────┐
 * │ 1. __global__     — 声明一个 kernel，在 device 上执行，     │
 * │                     由 host 通过 <<< >>> 语法调用            │
 * │ 2. threadIdx      — 当前线程在 block 内的索引 (x/y/z)       │
 * │ 3. blockDim       — 每个 block 中线程的数量 (x/y/z)         │
 * │ 4. blockIdx       — 当前 block 在 grid 中的索引 (x/y/z)     │
 * │ 5. gridDim        — grid 中 block 的数量 (x/y/z)            │
 * │ 6. <<<grid,block>>> — kernel 启动配置:                     │
 * │    - grid:  grid 维度 (block 数量), 可以是 dim3 或 int      │
 * │    - block: block 维度 (线程数/block), 可以是 dim3 或 int   │
 * │ 7. Unified Memory — cudaMallocManaged, CPU/GPU 同一指针     │
 * │ 8. grid-stride loop — 用有限线程覆盖任意规模数据集的模式     │
 * └──────────────────────────────────────────────────────────────┘
 */

#include "tester.h"
#include <cmath>
#include <cuda_runtime.h>
#include <iostream>
#include <opencv2/core/cuda.hpp>

namespace cvtest::tester {

/**
 * @brief add: 单 block 向量加法, 仅用 threadIdx.x
 *
 * index = threadIdx.x, stride = blockDim.x
 * 仅适用于 1 个 block 的场景。
 * 如果 launch 多个 block, 各 block 的 threadIdx 重复,
 * 会导致多个线程处理同一元素 (结果错误但数据安全)。
 */
__global__ void add(int n, float *x, float *y) {
  int index = threadIdx.x;
  int stride = blockDim.x;
  for (int i = index; i < n; i += stride) {
    y[i] = x[i] + y[i];
  }
}

/**
 * @brief add2: 多 block 向量加法, 使用 blockIdx + threadIdx
 *
 * index = blockIdx.x * blockDim.x + threadIdx.x → 全局唯一线程编号
 * stride = blockDim.x * gridDim.x → 所有线程总数
 *
 * 无论 launch 多少个 block, 都能正确分工覆盖全部元素。
 */
__global__ void add2(int n, float *x, float *y) {
  int index = blockIdx.x * blockDim.x + threadIdx.x;
  int stride = blockDim.x * gridDim.x;

  // 仅线程 (0,0) 打印一次, 观察 gridDim 和 blockDim 的值
  if (threadIdx.x == 0 && blockIdx.x == 0) {
    printf("[add2 kernel] gridDim.x=%d, blockDim.x=%d, stride=%d\n", gridDim.x,
           blockDim.x, stride);
    printf("[add2 kernel] gridDim.y=%d, blockDim.y=%d, stride=%d\n", gridDim.y,
           blockDim.y, stride);
    printf("[add2 kernel] gridDim.z=%d, blockDim.z=%d, stride=%d\n", gridDim.z,
           blockDim.z, stride);
  }

  for (int i = index; i < n; i += stride) {
    y[i] = x[i] + y[i];
  }
}

/**
 * @brief 测试 add — 单 block : <<<1, 256>>>
 *
 * 预期输出: (无 printf, add 不打印)
 */
TEST_F(Tester, AddSingleBlock) {
  const int N = 1 << 20;
  float *x, *y;
  cudaMallocManaged(&x, N * sizeof(float));
  cudaMallocManaged(&y, N * sizeof(float));
  for (int i = 0; i < N; i++) {
    x[i] = 1.0f;
    y[i] = 2.0f;
  }

  std::cout << ">>> Launch add<<<1, 256>>>\n";
  add<<<1, 256>>>(N, x, y);
  cudaDeviceSynchronize();

  float maxError = 0.0f;
  for (int i = 0; i < N; i++)
    maxError = fmax(maxError, fabs(y[i] - 3.0f));
  std::cout << "Max error: " << maxError << "\n";
  cudaFree(x);
  cudaFree(y);
}

/**
 * @brief 测试 add2 — 多 block : <<<4, 256>>>
 *
 * kernel 中 printf 会输出:
 *   [add2 kernel] gridDim.x=4, blockDim.x=256, stride=1024
 */
TEST_F(Tester, Add2MultiBlock) {
  const int N = 1 << 20;
  float *x, *y;
  cudaMallocManaged(&x, N * sizeof(float));
  cudaMallocManaged(&y, N * sizeof(float));
  for (int i = 0; i < N; i++) {
    x[i] = 1.0f;
    y[i] = 2.0f;
  }

  std::cout << ">>> Launch add2<<<4, 256>>>\n";
  add2<<<4, 256>>>(N, x, y);
  cudaDeviceSynchronize();

  float maxError = 0.0f;
  for (int i = 0; i < N; i++)
    maxError = fmax(maxError, fabs(y[i] - 3.0f));
  std::cout << "Max error: " << maxError << "\n";
  cudaFree(x);
  cudaFree(y);
}

TEST_F(Tester, ThrustTester) {}

} // namespace cvtest::tester
