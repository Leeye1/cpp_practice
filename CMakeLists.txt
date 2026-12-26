cmake_minimum_required(VERSION 3.20)

project(cpp_compiler_katas
  DESCRIPTION "Rustlings-style C++20 katas for systems / GPU compiler interviews"
  LANGUAGES CXX)

if(NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  message(FATAL_ERROR
    "[katas] 需要 GCC 或 Clang（Linux / WSL2）。当前编译器: ${CMAKE_CXX_COMPILER_ID}")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # 给 clangd / IDE 用

# OFF（默认）：编译 stageN_*/ 下的题面代码 —— 你要修改的就是它们。
# ON        ：用 solutions/ 下同名文件替换题面实现，裁判代码保持不变，
#             用于确认"参考解能通过全部裁判"。
option(KATAS_USE_SOLUTIONS "Build solutions/ instead of the exercise files" OFF)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(KataHelpers)   # katas::flags + kata_add()

enable_testing()

# 自动发现已发布的阶段（尚未生成的阶段只有 README，没有 CMakeLists.txt）。
foreach(stage IN ITEMS stage1_core stage2_memory stage3_compiler_blocks stage4_capstone_ir)
  if(EXISTS "${PROJECT_SOURCE_DIR}/${stage}/CMakeLists.txt")
    add_subdirectory(${stage})
  endif()
endforeach()

if(KATAS_USE_SOLUTIONS)
  message(STATUS "[katas] 模式: SOLUTIONS（参考解 + 原裁判）")
else()
  message(STATUS "[katas] 模式: EXERCISES（题面代码，预期大量测试失败）")
endif()
