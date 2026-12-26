#include "exercise.hpp"
#include <type_traits>
static_assert(std::is_same_v<decltype(kata::s2_06::sum_prefix(std::span<const int>{},0)),int>);
