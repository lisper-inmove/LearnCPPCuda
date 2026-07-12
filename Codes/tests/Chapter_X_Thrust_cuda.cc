/**
 * @file Chapter_X_Thrust_cuda.cc
 * @brief Thrust 示例 — device_vector, sort, reduce, transform, for_each
 */

#include "tester.h"
#include <cstdio>
#include <thrust/copy.h>
#include <thrust/count.h>
#include <thrust/device_vector.h>
#include <thrust/execution_policy.h>
#include <thrust/fill.h>
#include <thrust/functional.h>
#include <thrust/host_vector.h>
#include <thrust/reduce.h>
#include <thrust/sequence.h>
#include <thrust/sort.h>
#include <thrust/transform.h>

#include <iostream>

namespace cvtest::tester {

// ── 辅助 functor ──
struct square {
  __host__ __device__ float operator()(float x) const { return x * x; }
};

struct is_positive {
  __host__ __device__ bool operator()(float x) const { return x > 0.0f; }
};

// ── 测试 device_vector 构造 & 拷贝 ──
TEST_F(Tester, ThrustDeviceVectorCopy) {
  thrust::host_vector<int> h_vec = {5, 2, 8, 1, 9, 3};
  thrust::device_vector<int> d_vec = h_vec;

  EXPECT_EQ(d_vec.size(), 6);
  EXPECT_EQ(h_vec[0], 5);

  thrust::host_vector<int> h_back = d_vec; // device → host 自动拷贝
  EXPECT_EQ(h_back[2], 8);
}

// ── 测试 sort ──
TEST_F(Tester, ThrustSort) {
  thrust::device_vector<int> d_vec = {5, 2, 8, 1, 9, 3};

  thrust::sort(d_vec.begin(), d_vec.end());

  thrust::host_vector<int> h_vec = d_vec;
  std::cout << "Sorted: ";
  for (auto v : h_vec)
    std::cout << v << " ";
  std::cout << "\n";

  EXPECT_EQ(h_vec[0], 1);
  EXPECT_EQ(h_vec[h_vec.size() - 1], 9);
}

// ── 测试 reduce ──
TEST_F(Tester, ThrustReduce) {
  thrust::device_vector<float> d_vec(1000, 1.0f);

  float sum =
      thrust::reduce(d_vec.begin(), d_vec.end(), 0.0f, thrust::plus<float>());

  std::cout << "Sum of 1000 ones: " << sum << "\n";
  EXPECT_FLOAT_EQ(sum, 1000.0f);
}

// ── 测试 transform ──
TEST_F(Tester, ThrustTransform) {
  thrust::device_vector<float> d_in = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
  thrust::device_vector<float> d_out(5);

  thrust::transform(d_in.begin(), d_in.end(), d_out.begin(), square());

  thrust::host_vector<float> h_out = d_out;
  std::cout << "Squares: ";
  for (auto v : h_out)
    std::cout << v << " ";
  std::cout << "\n";

  EXPECT_FLOAT_EQ(h_out[0], 1.0f);
  EXPECT_FLOAT_EQ(h_out[4], 25.0f);
}

// ── 测试 sequence + fill ──
TEST_F(Tester, ThrustSequenceAndFill) {
  thrust::device_vector<int> d_seq(10);
  thrust::sequence(d_seq.begin(), d_seq.end(), 0); // 0,1,2,...,9

  int total = thrust::reduce(d_seq.begin(), d_seq.end(), 0);
  EXPECT_EQ(total, 45);

  thrust::fill(d_seq.begin(), d_seq.end(), 7);
  total = thrust::reduce(d_seq.begin(), d_seq.end(), 0);
  EXPECT_EQ(total, 70);
}

// ── 测试 count ──
TEST_F(Tester, ThrustCount) {
  thrust::device_vector<float> d_vec = {-1.0f, 2.0f, -3.0f, 4.0f, 0.0f};

  int positive_count =
      thrust::count_if(d_vec.begin(), d_vec.end(), is_positive());

  std::cout << "Positive count: " << positive_count << "\n";
  EXPECT_EQ(positive_count, 2);
}

TEST_F(Tester, GetCUDAInfoTester) {
  // 有几个GPU
  int deviceCount = 0;
  cudaGetDeviceCount(&deviceCount);
  if (deviceCount == 0) {
    return;
  }
  std::cout << "cuda Get Device Count: " << deviceCount << " \n";
  int dev = 0; // 使用第一个GPU
  int driverVersion = 0;
  int runtimeVersion = 0;
  cudaSetDevice(dev);
  cudaDeviceProp deviceProp;
  cudaGetDeviceProperties(&deviceProp, dev);
  printf("Device %d: '%s' \n", dev, deviceProp.name);

  cudaDriverGetVersion(&driverVersion);
  cudaRuntimeGetVersion(&runtimeVersion);
  printf("    CUDA Driver Version / Runtime Version   %d.%d / %d.%d\n",
         driverVersion / 1000, (driverVersion % 1000) / 10,
         runtimeVersion / 1000, (runtimeVersion % 1000) / 10);
}

} // namespace cvtest::tester
