# CUDA 13.0 Thrust clangd 补全 — stubs 方案

## 概述

在 CUDA 13.0 + clangd 环境中，由于 CCCL (C++ Core Compute Libraries) 使用了 nvcc 专用的高级模板元编程技术（concepts、requires clauses、编译器内置类型萃取），开源 clangd 前端无法完成 `device_allocator` / `vector_base` 的模板实例化。结果是 `device_vector<T>` 在 clangd 的 AST 中被标记为不完整类型，`d_vec.` 自动补全为空。

通过创建简化的 **stub 头文件**声明 thrust 类接口，让 clangd 绕过 CCCL 真实头文件，直接获得正确的类型信息来提供补全和跳转。nvcc 编译时不受影响——它走真实 CCCL 路径。

## 基本概念

- **CCCL**（C++ Core Compute Libraries）：CUDA 13.0 将 Thrust、CUB、libcudacxx 合并为 CCCL，物理路径 `/usr/local/cuda-13.0/include/cccl/`
- **clangd**：基于 LLVM 的 C/C++ LSP 服务器，通过解析源码 AST 提供补全、跳转、诊断
- **stubs**：简化版头文件，只包含 public 接口声明，去掉复杂模板 implementation 细节
- **include 路径优先级**：clangd 按 `-I` 声明顺序查找头文件，**先找到的优先使用**

## 基本原理

### 问题链路：clangd 无法解析 CCCL 模板

```text
thrust::device_vector<T>
  └── 继承 → detail::vector_base<T, device_allocator<T>>
               └── 依赖 → device_allocator<T>
                            └── 依赖 → cuda::std::allocator<T>
                                         └── 使用 concepts / requires / __builtin_traits
                                              └── ❌ clangd 解析失败 → 类型标记为"不完整"
                                                   └── device_vector<int> 无任何可见成员
                                                        └── d_vec. 补全列表为空
```

### stubs 绕过原理

```text
真实 CCCL 路径:
  /usr/local/cuda-13.0/include/cccl/thrust/device_vector.h
    → 复杂模板继承链 → clangd 解析失败

stubs 路径 (更高 -I 优先级):
  .clangd_stubs/thrust/device_vector.h
    → flat class device_vector { begin(); end(); ... } → clangd 解析成功 ✅
```

clangd 的 `-I` 搜索顺序：

```yaml
CompileFlags:
  Add:
    - "-I(...)/.clangd_stubs"          # ① 先在这里找 thrust/device_vector.h → 命中 stub
    - "-I/usr/local/cuda-13.0/include/cccl"  # ② 真实 CCCL，不会被用到（已被 stub 拦截）
```

nvcc 编译时不读取 `.clangd`，直接从 `/usr/local/cuda-13.0/include/cccl/` 编译真实头文件。

## 解决什么样的问题

- clangd-18 下 39+ 个 CCCL 模板假阳性诊断 → **0 错误**
- clangd-22 下 `no_member` / `typename_nested_not_found` 级联假阳性 → **0 错误**
- `device_vector` / `host_vector` 成员函数补全（`begin` / `end` / `size` / `push_back` / `data` 等）→ **正常工作**
- `thrust::sort` / `thrust::reduce` / `thrust::transform` 等算法函数补全 → **正常工作**
- nvcc 真实编译 → **不受影响**（stubs 仅对 clangd 可见）

## 使用场景

- **CUDA 13.0 + Thrust** 开发中需要 `device_vector` / `host_vector` 的成员补全
- **thrust 命名空间**下算法函数（`sort`、`reduce`、`transform`、`copy` 等）的补全
- 同时需要 `-x cuda` 模式来支持 kernel 语法（`__global__`、`<<<>>>`）
- 不适合：纯 kernel 文件（不含 thrust 的 `*_cuda.cc`），stubs 不增加负担但也不必要

## 代码示例

### 1. `.clangd` 配置

```yaml
# 全局：移除 nvcc 专有参数，clangd 无法识别
CompileFlags:
  Remove:
    - "--options-file*"
    - "-forward-unknown-to-host-compiler"
    - "--generate-code=*"

---
# *_cuda.cc：CUDA 模式 + stubs 优先
If:
  PathMatch: .*_cuda\.cc$
CompileFlags:
  Add:
    - "-x"
    - "cuda"
    - "--cuda-path=/usr/local/cuda-13.0"
    - "--no-cuda-version-check"
    - "-I/usr/local/cuda-13.0/include"
    - "-I.clangd_stubs"                    # ← stubs 路径，在 CCCL 之前
    - "-I/usr/local/cuda-13.0/include/cccl"
    - "-ferror-limit=0"
  Remove:
    - "-x"
Diagnostics:
  Suppress:
    # CCCL 模板假阳
    - template_arg_list_different_arity
    - nested_name_spec_non_tag
    - template_instantiate_undefined
    - typename_nested_not_found
    # CCCL 级联 + GPU device mode host-symbol 假阳
    - no_member
    - no_member_suggest
    - no_member_template_suggest
    - ovl_no_viable_function_in_call
    - ovl_no_viable_function_in_init
    - ovl_no_oper
    - typecheck_nonviable_condition
    - typecheck_invalid_operands
    - init_conversion_failed
    # 防止 fatal_too_many_errors 截断
    - fatal_too_many_errors
  ClangTidy:
    Remove: "*"
```

### 2. 核心 stub 文件结构

```
.clangd_stubs/
└── thrust/
    ├── device_vector.h    ← 核心：所有类型 + 自由函数的简化声明
    ├── host_vector.h      ← #include "device_vector.h"
    ├── sort.h             ← #include "device_vector.h"
    ├── reduce.h           ← #include "device_vector.h"
    ├── transform.h        ← #include "device_vector.h"
    ├── copy.h             ← #include "device_vector.h"
    ├── fill.h             ← #include "device_vector.h"
    ├── sequence.h         ← #include "device_vector.h"
    ├── count.h            ← #include "device_vector.h"
    ├── for_each.h         ← #include "device_vector.h"
    ├── scan.h             ← #include "device_vector.h"
    ├── binary_search.h    ← #include "device_vector.h"
    ├── functional.h       ← #include "device_vector.h"
    └── execution_policy.h ← #include "device_vector.h"
```

### 3. `device_vector.h` stub 核心内容（简化）

```cpp
#pragma once

#include <stddef.h>
#include <stdint.h>

#ifndef __host__
#define __host__
#endif
#ifndef __device__
#define __device__
#endif

namespace std {
template <typename> class allocator;
template <typename> class initializer_list;
}

namespace thrust {

namespace detail {
template <typename T> class device_ptr { /* ... */ };
template <typename T> class device_reference { /* ... */ };
template <typename T> class device_allocator { /* ... */ };
}

// device_vector — flat class 声明，无继承、无复杂模板
template <typename T, typename Alloc = detail::device_allocator<T>>
class device_vector {
public:
  using iterator       = detail::device_ptr<T>;
  using const_iterator = detail::device_ptr<const T>;

  device_vector() = default;
  explicit device_vector(size_t n);
  device_vector(std::initializer_list<T> il);

  // iterators
  iterator begin();
  iterator end();
  // capacity
  bool   empty() const;
  size_t size() const;
  void   resize(size_t n);
  void   reserve(size_t n);
  // element access
  T& operator[](size_t n);
  T& front();
  T& back();
  T* data();
  // modifiers
  void push_back(const T& value);
  void pop_back();
  void clear();
  // ...
};

// host_vector — 类似 device_vector，使用 std::allocator
template <typename T, typename Alloc = std::allocator<T>>
class host_vector {
  // ... 相同接口 ...
};

// 自由函数
template <typename RandomIt> void sort(RandomIt first, RandomIt last);
template <typename InputIt, typename T> T reduce(InputIt first, InputIt last, T init);
template <typename InputIt, typename OutputIt, typename UnaryOp>
OutputIt transform(InputIt first, InputIt last, OutputIt result, UnaryOp op);
// ... fill, copy, count, sequence, for_each, scan ...

} // namespace thrust
```

### 4. Neovim LSP 配置

```lua
-- ~/.config/nvim/lua/plugins/lsp.lua
return {
  {
    "neovim/nvim-lspconfig",
    opts = {
      servers = {
        clangd = {
          cmd = {
            vim.fn.expand("~/.local/share/nvim/mason/bin/clangd"),
            "--background-index",
            "--clang-tidy=false",
          },
        },
      },
    },
  },
}
```

## 相关链接

- [CCCL GitHub](https://github.com/NVIDIA/cccl)
- [clangd 文档](https://clangd.llvm.org/)
- [[CUDA-13.0-环境配置]]
- [[Neovim-CUDA-开发环境]]

---
*创建时间：2026-07-12*
*标签：#CUDA #clangd #Thrust #LSP #Neovim*
