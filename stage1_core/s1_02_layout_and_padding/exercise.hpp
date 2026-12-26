#pragma once
// =============================================================================
// s1_02 · 结构体布局、对齐与 padding（纯头文件题）
//
// 目标平台：x86-64 / AArch64 Linux（LP64：指针与 uint64_t 都是 8 字节、8 字节对齐）。
// 不允许使用 #pragma pack / __attribute__((packed)) —— 它们会制造未对齐访问，
// 在很多 GPU / RISC 后端上要么很慢，要么直接是硬件异常。
// =============================================================================

#include <cstddef>
#include <cstdint>
#include <string>

namespace kata::s1_02 {

// -----------------------------------------------------------------------------
// Part A0：先【手算】，再编译。不要修改 InstrHeaderOriginal。
// -----------------------------------------------------------------------------
struct InstrHeaderOriginal {
    bool has_side_effects; 
    std::uint64_t id; 
    std::uint8_t opcode; 
    std::uint32_t num_operands; 
    bool is_terminator; 
    std::uint16_t flags;
};

// TODO(A0): 写出你手算的结果（面试中经常要求白板计算）。
inline constexpr std::size_t kPredictedSizeofOriginal = 32;
inline constexpr std::size_t kPredictedOffsetofNumOperands = 20;
inline constexpr std::size_t kPredictedOffsetofFlags = 26;

// -----------------------------------------------------------------------------
// Part A：IR 指令头。一个大函数里有上百万条指令，每条省 8 字节就是几 MB 的缓存压力。
// TODO(A): 只通过【调整字段顺序】把 sizeof 降到最小（字段名与类型都不许改）。
// -----------------------------------------------------------------------------
struct InstrHeader {
    std::uint64_t id;
    std::uint32_t num_operands;
    std::uint16_t flags;
    std::uint8_t opcode;
    bool has_side_effects;
    bool is_terminator;
};

// -----------------------------------------------------------------------------
// Part B：空成员也占空间
//   StatelessAllocator 没有任何数据成员（类似 std::allocator），但作为成员时
//   它仍然至少占 1 字节，再加上对齐 padding……
// TODO(B): 保留名为 alloc 的成员，让 sizeof(OperandList) == 16。
// -----------------------------------------------------------------------------
struct StatelessAllocator {};

struct OperandList {
    std::uint32_t* data = nullptr;
    std::uint32_t size = 0;
    std::uint32_t capacity = 0;
    [[no_unique_address]] StatelessAllocator alloc;
};

// -----------------------------------------------------------------------------
// Part C：伪共享（false sharing）
//   每个工作线程独占一个计数器，放在一个数组里。相邻计数器落在同一条 64 字节
//   cache line 上时，多核会疯狂互相使对方的缓存行失效。
// TODO(C): 让每个 LaneCounter 独占一条 64 字节 cache line（数组中也一样）。
// -----------------------------------------------------------------------------
inline constexpr std::size_t kCacheLineBytes = 64;

struct alignas(kCacheLineBytes) LaneCounter {
    std::uint64_t value = 0;
};

// -----------------------------------------------------------------------------
// Part D：GPU kernel 参数段（kernarg segment）的 ABI 布局
//   这个结构体会被逐字节 memcpy 到设备内存，设备端代码按下面的【固定偏移】读取：
//
//     offset  0 : std::uint64_t input_ptr    设备地址
//     offset  8 : std::uint64_t output_ptr   设备地址
//     offset 16 : std::uint32_t n            元素个数
//     offset 20 : float         scale
//     offset 24 : std::uint32_t debug_id     调试用的 kernel 编号
//     offset 28 : std::uint32_t reserved     显式填充，必须为 0
//     sizeof == 32, alignof == 8
//
// TODO(D): 让 KernelArgs 精确符合上述 ABI，并且可以安全地逐字节拷贝。
//          （同时修改 make_kernel_args）
// -----------------------------------------------------------------------------
struct KernelArgs {
    std::uint64_t input_ptr=0;
    std::uint64_t output_ptr=0;
    std::uint32_t n=0;
    float scale=0.0f;
    std::uint32_t debug_id=0;
    std::uint32_t reserved =0;
};

inline KernelArgs make_kernel_args(std::uint64_t input_ptr, std::uint64_t output_ptr,
                                   std::uint32_t n, float scale, std::uint32_t debug_id) {
    KernelArgs args{};
    args.n = n;
    args.input_ptr = input_ptr;
    args.scale = scale;
    args.output_ptr = output_ptr;
    args.debug_id = debug_id;
    return args;
}

}  // namespace kata::s1_02
