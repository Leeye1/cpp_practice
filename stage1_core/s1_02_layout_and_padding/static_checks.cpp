// 编译期裁判：本文件必须能【编译通过】。不要修改本文件。
#include "exercise.hpp"

#include <concepts>
#include <cstddef>
#include <type_traits>

using namespace kata::s1_02;

static_assert(sizeof(void*) == 8 && alignof(std::uint64_t) == 8,
              "本题假设 LP64 平台（x86-64 / AArch64 Linux）");

// ---------------------------------- Part A0 ---------------------------------
static_assert(kPredictedSizeofOriginal == sizeof(InstrHeaderOriginal),
              "A0: 你对 sizeof(InstrHeaderOriginal) 的预测不对");
static_assert(kPredictedOffsetofNumOperands == offsetof(InstrHeaderOriginal, num_operands),
              "A0: 你对 offsetof(InstrHeaderOriginal, num_operands) 的预测不对");
static_assert(kPredictedOffsetofFlags == offsetof(InstrHeaderOriginal, flags),
              "A0: 你对 offsetof(InstrHeaderOriginal, flags) 的预测不对");

// ---------------------------------- Part A ----------------------------------
static_assert(std::is_same_v<decltype(InstrHeader::has_side_effects), bool> &&
                  std::is_same_v<decltype(InstrHeader::id), std::uint64_t> &&
                  std::is_same_v<decltype(InstrHeader::opcode), std::uint8_t> &&
                  std::is_same_v<decltype(InstrHeader::num_operands), std::uint32_t> &&
                  std::is_same_v<decltype(InstrHeader::is_terminator), bool> &&
                  std::is_same_v<decltype(InstrHeader::flags), std::uint16_t>,
              "A: 字段名与类型必须保持不变");
static_assert(alignof(InstrHeader) == 8, "A: 不允许用 packed / pragma pack 破坏对齐");
static_assert(std::is_standard_layout_v<InstrHeader> && std::is_trivially_copyable_v<InstrHeader>,
              "A: InstrHeader 应保持为平凡的 standard-layout 类型");
static_assert(sizeof(InstrHeader) == 24, "A: 只靠重排字段，sizeof(InstrHeader) 可以降到 24");

// ---------------------------------- Part B ----------------------------------
template <class T>
concept HasAllocMember = requires(T& l) {
    { l.alloc } -> std::same_as<StatelessAllocator&>;
};
static_assert(std::is_empty_v<StatelessAllocator>, "B: StatelessAllocator 必须保持为空类");
static_assert(HasAllocMember<OperandList>, "B: OperandList 必须保留名为 alloc 的成员");
static_assert(sizeof(OperandList) == 16,
              "B: 空成员不应再占用空间：sizeof(OperandList) 应为 16");

// ---------------------------------- Part C ----------------------------------
static_assert(std::is_same_v<decltype(LaneCounter::value), std::uint64_t>,
              "C: 保持 value 字段");
static_assert(alignof(LaneCounter) == kCacheLineBytes,
              "C: LaneCounter 应按 cache line（64 字节）对齐");
static_assert(sizeof(LaneCounter) == kCacheLineBytes,
              "C: 一个 LaneCounter 恰好占一条 cache line");

// ---------------------------------- Part D ----------------------------------
static_assert(std::is_trivially_copyable_v<KernelArgs>,
              "D: 要被 memcpy 到设备内存的类型必须是 trivially copyable");
static_assert(std::is_standard_layout_v<KernelArgs>,
              "D: offsetof 只对 standard-layout 类型有明确定义");
static_assert(sizeof(KernelArgs) == 32 && alignof(KernelArgs) == 8, "D: sizeof/alignof 不符合 ABI");
static_assert(offsetof(KernelArgs, input_ptr) == 0, "D: input_ptr 应位于 offset 0");
static_assert(offsetof(KernelArgs, output_ptr) == 8, "D: output_ptr 应位于 offset 8");
static_assert(offsetof(KernelArgs, n) == 16, "D: n 应位于 offset 16");
static_assert(offsetof(KernelArgs, scale) == 20, "D: scale 应位于 offset 20");
static_assert(offsetof(KernelArgs, debug_id) == 24, "D: debug_id 应位于 offset 24");
static_assert(offsetof(KernelArgs, reserved) == 28, "D: reserved 应位于 offset 28");
static_assert(std::is_same_v<decltype(KernelArgs::input_ptr), std::uint64_t> &&
                  std::is_same_v<decltype(KernelArgs::output_ptr), std::uint64_t> &&
                  std::is_same_v<decltype(KernelArgs::n), std::uint32_t> &&
                  std::is_same_v<decltype(KernelArgs::scale), float> &&
                  std::is_same_v<decltype(KernelArgs::debug_id), std::uint32_t> &&
                  std::is_same_v<decltype(KernelArgs::reserved), std::uint32_t>,
              "D: 字段类型不符合 ABI");
static_assert(sizeof(KernelArgs::input_ptr) + sizeof(KernelArgs::output_ptr) +
                      sizeof(KernelArgs::n) + sizeof(KernelArgs::scale) +
                      sizeof(KernelArgs::debug_id) + sizeof(KernelArgs::reserved) ==
                  sizeof(KernelArgs),
              "D: 不允许存在隐式 padding（也不允许多余字段）");
