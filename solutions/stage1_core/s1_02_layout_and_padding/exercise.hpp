#pragma once

#include <cstddef>
#include <cstdint>

namespace kata::s1_02 {

struct InstrHeaderOriginal {
    bool has_side_effects;
    std::uint64_t id;
    std::uint8_t opcode;
    std::uint32_t num_operands;
    bool is_terminator;
    std::uint16_t flags;
};

inline constexpr std::size_t kPredictedSizeofOriginal = 32;
inline constexpr std::size_t kPredictedOffsetofNumOperands = 20;
inline constexpr std::size_t kPredictedOffsetofFlags = 26;

struct InstrHeader {
    std::uint64_t id;
    std::uint32_t num_operands;
    std::uint16_t flags;
    std::uint8_t opcode;
    bool has_side_effects;
    bool is_terminator;
};

struct StatelessAllocator {};

struct OperandList {
    [[no_unique_address]] StatelessAllocator alloc;
    std::uint32_t* data = nullptr;
    std::uint32_t size = 0;
    std::uint32_t capacity = 0;
};

inline constexpr std::size_t kCacheLineBytes = 64;

struct alignas(kCacheLineBytes) LaneCounter {
    std::uint64_t value = 0;
};

struct KernelArgs {
    std::uint64_t input_ptr = 0;
    std::uint64_t output_ptr = 0;
    std::uint32_t n = 0;
    float scale = 0.0F;
    std::uint32_t debug_id = 0;
    std::uint32_t reserved = 0;
};

inline KernelArgs make_kernel_args(std::uint64_t input_ptr, std::uint64_t output_ptr,
                                   std::uint32_t n, float scale, std::uint32_t debug_id) {
    return KernelArgs{input_ptr, output_ptr, n, scale, debug_id, 0};
}

}  // namespace kata::s1_02
