#pragma once
#include "../../stage3_compiler_blocks/s3_02_bitset/exercise.hpp"
#include <optional>
#include <span>
namespace kata::ir::gpu {
enum class Uniformity { Uniform, Divergent };
struct ValueState { Uniformity uniformity=Uniformity::Uniform; std::optional<int> constant; };
ValueState thread_id() noexcept;
ValueState constant(int value) noexcept;
ValueState arithmetic(ValueState lhs,ValueState rhs,char op);
ValueState phi(std::span<const ValueState> incoming,bool control_is_divergent);
std::size_t live_value_peak(std::span<const kata::s3_02::BitSet> live_sets) noexcept;
}
