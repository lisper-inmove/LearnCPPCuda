cmake_minimum_required(VERSION 3.16)
project(CPPCuda VERSION 1.0.0 LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CUDA_STANDARD 20)
set(CMAKE_CUDA_STANDARD_REQUIRED ON)
set(CMAKE_CUDA_ARCHITECTURES "120")
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 生成编译命令数据库（用于VSCode等IDE）
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

message(STATUS "Current build type: ${CMAKE_BUILD_TYPE}")

# 设置编译选项
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU" OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  # 启用更多警告
  add_compile_options(-Wall -Wextra -Wpedantic)

  # 对于Debug模式，启用调试信息
  if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-g -O0)
  endif()

  # 对于Release模式，启用优化
  if(CMAKE_BUILD_TYPE STREQUAL "Release")
    add_compile_options(-O3 -DNDEBUG)
  endif()
endif()

include(config/opencv.cmake)
include(config/main.cmake)

if(WIN32)
  include(config/windows/windows.cmake)
endif()

if(LINUX)
  include(config/linux/linux.cmake)
endif()

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_BINARY_DIR}/compile_commands.json
        ${CMAKE_SOURCE_DIR}/compile_commands.json
    COMMENT "Copying compile_commands.json to source directory"
)
