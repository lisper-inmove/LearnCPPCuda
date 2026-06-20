#include "tester.h"
#include <cuda_runtime.h>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace cvtest::tester {

namespace {

// 辅助: 字节 → 人类可读字符串
std::string bytesToStr(size_t bytes) {
  const char *units[] = {"B", "KB", "MB", "GB"};
  int i = 0;
  double size = static_cast<double>(bytes);
  while (size >= 1024.0 && i < 3) {
    size /= 1024.0;
    i++;
  }
  std::ostringstream oss;
  oss << std::fixed << std::setprecision(2) << size << " " << units[i];
  return oss.str();
}

// 辅助: 频率 kHz → 可读字符串
std::string khzToStr(int khz) {
  if (khz >= 1000000) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << (khz / 1e6) << " GHz";
    return oss.str();
  }
  std::ostringstream oss;
  oss << std::fixed << std::setprecision(0) << (khz / 1e3) << " MHz";
  return oss.str();
}

// 辅助: 分隔行
void printSeparator(const std::string &title) {
  std::cout << "\n"
            << std::setfill('=') << std::setw(60) << "" << "\n"
            << "  " << title << "\n"
            << std::setfill('=') << std::setw(60) << "" << "\n";
}

// CUDA 调用宏: 出错时打印信息但不中断
#define CUDA_CALL(call)                                                       \
  do {                                                                        \
    cudaError_t err = call;                                                   \
    if (err != cudaSuccess) {                                                 \
      std::cerr << "CUDA error " << cudaGetErrorString(err)                   \
                << " at line " << __LINE__ << " (" << #call << ")\n";         \
    }                                                                         \
  } while (0)

// 读取单个属性 (int)
#define ATTR_INT(dst, dev, attr) CUDA_CALL(cudaDeviceGetAttribute(&(dst), attr, dev))

// 输出一行：标签 + 值
void printRow(const std::string &label, const std::string &value) {
  std::cout << std::left << std::setfill(' ') << std::setw(30) << label
            << ": " << value << "\n";
}

} // anonymous namespace

TEST_F(Tester, CUDAInfoTester) {
  // ========== 1. 设备数量 ==========
  int deviceCount = 0;
  CUDA_CALL(cudaGetDeviceCount(&deviceCount));
  std::cout << "\nCUDA-capable devices: " << deviceCount << "\n";

  // ========== 2. CUDA 版本 ==========
  int driverVer = 0, runtimeVer = 0;
  CUDA_CALL(cudaDriverGetVersion(&driverVer));
  CUDA_CALL(cudaRuntimeGetVersion(&runtimeVer));
  std::cout << "CUDA Driver  Version: " << (driverVer / 1000) << "."
            << ((driverVer % 1000) / 10) << "\n";
  std::cout << "CUDA Runtime Version: " << (runtimeVer / 1000) << "."
            << ((runtimeVer % 1000) / 10) << "\n";

  // ========== 3. 遍历每个设备 ==========
  for (int dev = 0; dev < deviceCount; dev++) {
    CUDA_CALL(cudaSetDevice(dev));

    cudaDeviceProp p{};
    CUDA_CALL(cudaGetDeviceProperties(&p, dev));

    // ----- 3a. 基本信息 -----
    printSeparator("Device #" + std::to_string(dev));
    printRow("Name", p.name);

    std::ostringstream cc;
    cc << p.major << "." << p.minor;
    printRow("Compute Capability", cc.str());

    // UUID
    {
      std::ostringstream uuid;
      for (int i = 0; i < 16; i++) {
        uuid << std::hex << std::setfill('0') << std::setw(2)
             << static_cast<int>(p.uuid.bytes[i]);
        if (i == 3 || i == 5 || i == 7 || i == 9)
          uuid << "-";
      }
      printRow("UUID", uuid.str());
    }

    printRow("PCI Bus ID", std::to_string(p.pciBusID));
    printRow("PCI Device ID", std::to_string(p.pciDeviceID));
    printRow("PCI Domain ID", std::to_string(p.pciDomainID));

    // GPU PCI combined IDs (CUDA 13.0 新增)
    printRow("GPU PCI Device ID",
             std::to_string(p.gpuPciDeviceID));
    printRow("GPU PCI Subsystem ID",
             std::to_string(p.gpuPciSubsystemID));

    // ----- 3b. 内存信息 -----
    printSeparator("Memory");
    printRow("Total Global Memory", bytesToStr(p.totalGlobalMem));
    printRow("Shared Memory / Block", bytesToStr(p.sharedMemPerBlock));
    printRow("Shared Mem / Block (optin)",
             bytesToStr(p.sharedMemPerBlockOptin));
    printRow("Shared Memory / SM", bytesToStr(p.sharedMemPerMultiprocessor));
    printRow("Reserved Shared / Block",
             bytesToStr(p.reservedSharedMemPerBlock));
    printRow("Total Constant Memory", bytesToStr(p.totalConstMem));
    {
      int v = 0;
      ATTR_INT(v, dev, cudaDevAttrL2CacheSize);
      printRow("L2 Cache Size", bytesToStr(static_cast<size_t>(v)));
    }
    printRow("Max Persisting L2 Cache",
             bytesToStr(static_cast<size_t>(p.persistingL2CacheMaxSize)));
    {
      int v = 0;
      ATTR_INT(v, dev, cudaDevAttrGlobalMemoryBusWidth);
      printRow("Memory Bus Width",
               std::to_string(v) + " bits");
    }
    {
      int v = 0;
      ATTR_INT(v, dev, cudaDevAttrMemoryClockRate);
      printRow("Memory Clock Rate", khzToStr(v));
    }

    // Unified / Managed Memory
    printRow("Managed Memory",
             p.managedMemory ? "Yes" : "No");
    printRow("Concurrent Managed Access",
             p.concurrentManagedAccess ? "Yes" : "No");
    printRow("Direct Managed Mem (host)",
             p.directManagedMemAccessFromHost ? "Yes" : "No");
    printRow("Pageable Memory Access",
             p.pageableMemoryAccess ? "Yes" : "No");
    printRow("Pageable Mem (host pagetable)",
             p.pageableMemoryAccessUsesHostPageTables ? "Yes" : "No");

    // 当前可用内存
    {
      size_t freeMem = 0, totalMem = 0;
      CUDA_CALL(cudaMemGetInfo(&freeMem, &totalMem));
      printRow("Free Memory (now)", bytesToStr(freeMem));
      printRow("Total Memory (now)", bytesToStr(totalMem));
    }

    // ----- 3c. 执行模型 -----
    printSeparator("Execution Model");
    printRow("Warp Size", std::to_string(p.warpSize));
    printRow("Max Threads / Block", std::to_string(p.maxThreadsPerBlock));
    printRow("Max Threads / SM",
             std::to_string(p.maxThreadsPerMultiProcessor));
    printRow("Max Blocks / SM",
             std::to_string(p.maxBlocksPerMultiProcessor));

    std::ostringstream bdim;
    bdim << "(" << p.maxThreadsDim[0] << ", " << p.maxThreadsDim[1] << ", "
         << p.maxThreadsDim[2] << ")";
    printRow("Max Block Dim", bdim.str());

    std::ostringstream gdim;
    gdim << "(" << p.maxGridSize[0] << ", " << p.maxGridSize[1] << ", "
         << p.maxGridSize[2] << ")";
    printRow("Max Grid Dim", gdim.str());

    // ----- 3d. SM 与频率 -----
    printSeparator("Multiprocessors & Clocks");
    printRow("Multiprocessors (SMs)",
             std::to_string(p.multiProcessorCount));

    {
      int v = 0;
      ATTR_INT(v, dev, cudaDevAttrClockRate);
      printRow("GPU Clock Rate", khzToStr(v));
    }

    // ----- 3e. 寄存器与分配参数 -----
    printSeparator("Registers & Limits");
    printRow("Registers / Block", std::to_string(p.regsPerBlock));
    printRow("Registers / SM", std::to_string(p.regsPerMultiprocessor));
    printRow("Max Pitch (memcpy)",
             bytesToStr(static_cast<size_t>(p.memPitch)));
    printRow("Texture Alignment",
             bytesToStr(p.textureAlignment));
    printRow("Texture Pitch Alignment",
             bytesToStr(p.texturePitchAlignment));

    // ----- 3f. 特性标志 -----
    printSeparator("Features & Capabilities");
    printRow("Concurrent Kernels",
             p.concurrentKernels ? "Yes" : "No");
    {
      int v = 0;
      ATTR_INT(v, dev, cudaDevAttrGpuOverlap);
      printRow("GPU Overlap (copy+exec)", v ? "Yes" : "No");
    }
    printRow("Async Engine Count", std::to_string(p.asyncEngineCount));
    printRow("Unified Addressing",
             p.unifiedAddressing ? "Yes" : "No");
    printRow("ECC Enabled", p.ECCEnabled ? "Yes" : "No");
    printRow("TCC Driver", p.tccDriver ? "Yes" : "No");
    printRow("Integrated GPU", p.integrated ? "Yes" : "No");
    printRow("Can Map Host Memory",
             p.canMapHostMemory ? "Yes" : "No");
    printRow("Compute Preemption",
             p.computePreemptionSupported ? "Yes" : "No");
    printRow("Stream Priorities",
             p.streamPrioritiesSupported ? "Yes" : "No");
    printRow("Global L1 Cache",
             p.globalL1CacheSupported ? "Yes" : "No");
    printRow("Local L1 Cache",
             p.localL1CacheSupported ? "Yes" : "No");
    printRow("Cooperative Launch",
             p.cooperativeLaunch ? "Yes" : "No");
    {
      int v = 0;
      ATTR_INT(v, dev, cudaDevAttrKernelExecTimeout);
      printRow("Kernel Exec Timeout", v ? "Yes" : "No");
    }

    {
      int mode = 0;
      ATTR_INT(mode, dev, cudaDevAttrComputeMode);
      const char *names[] = {"Default", "Exclusive (thread)", "Prohibited",
                             "Exclusive (process)"};
      printRow("Compute Mode",
               (mode < 4) ? names[mode] : "Unknown");
    }

    // ----- 3g. 纹理与表面 (上限) -----
    printSeparator("Textures & Surfaces");
    {
      std::ostringstream oss;
      oss << p.maxTexture1D << " (1D), " << p.maxTexture2D[0] << "x"
          << p.maxTexture2D[1] << " (2D), " << p.maxTexture3D[0] << "x"
          << p.maxTexture3D[1] << "x" << p.maxTexture3D[2] << " (3D)";
      printRow("Max Texture", oss.str());
    }
    printRow("Max Texture Cubemap", std::to_string(p.maxTextureCubemap));
    printRow("Max Surface 1D", std::to_string(p.maxSurface1D));
    {
      std::ostringstream oss;
      oss << p.maxSurface2D[0] << " x " << p.maxSurface2D[1];
      printRow("Max Surface 2D", oss.str());
    }
    {
      std::ostringstream oss;
      oss << p.maxSurface3D[0] << " x " << p.maxSurface3D[1] << " x "
          << p.maxSurface3D[2];
      printRow("Max Surface 3D", oss.str());
    }

    // ----- 3h. 高级特性 (CUDA 13.0 新增) -----
    printSeparator("Advanced (CUDA 13.0)");
    printRow("Cluster Launch", p.clusterLaunch ? "Yes" : "No");
    printRow("Unified Function Pointers",
             p.unifiedFunctionPointers ? "Yes" : "No");
    printRow("Host Native Atomic",
             p.hostNativeAtomicSupported ? "Yes" : "No");
    printRow("Sparse CUDA Array",
             p.sparseCudaArraySupported ? "Yes" : "No");
    printRow("Deferred Mapping CUDA Array",
             p.deferredMappingCudaArraySupported ? "Yes" : "No");
    printRow("Memory Pools (cudaMallocAsync)",
             p.memoryPoolsSupported ? "Yes" : "No");
    printRow("GPU Direct RDMA",
             p.gpuDirectRDMASupported ? "Yes" : "No");
    printRow("Host Register",
             p.hostRegisterSupported ? "Yes" : "No");
    printRow("Host Register ReadOnly",
             p.hostRegisterReadOnlySupported ? "Yes" : "No");
    printRow("IPC Event", p.ipcEventSupported ? "Yes" : "No");
    printRow("Timeline Semaphore Interop",
             p.timelineSemaphoreInteropSupported ? "Yes" : "No");
    printRow("Can Use HostPtr (registered)",
             p.canUseHostPointerForRegisteredMem ? "Yes" : "No");

    // Multi-GPU / NUMA
    printRow("Multi-GPU Board",
             p.isMultiGpuBoard ? "Yes" : "No");
    if (p.isMultiGpuBoard) {
      printRow("Multi-GPU Group ID",
               std::to_string(p.multiGpuBoardGroupID));
    }
    printRow("NUMA Config", std::to_string(p.deviceNumaConfig));
    printRow("Device NUMA ID", std::to_string(p.deviceNumaId));
    printRow("Host NUMA ID", std::to_string(p.hostNumaId));
    printRow("MPS Enabled", p.mpsEnabled ? "Yes" : "No");
    printRow("Host NUMA Multi-node IPC",
             p.hostNumaMultinodeIpcSupported ? "Yes" : "No");

    std::cout << "\n"
              << std::setfill('=') << std::setw(60) << "" << "\n";
  }

  SUCCEED();
}

} // namespace cvtest::tester
