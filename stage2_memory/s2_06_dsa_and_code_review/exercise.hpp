#pragma once
#include <span>
#include <vector>
namespace kata::s2_06 {

std::vector<int> even_odd_sorted(std::span<const int> input);
int sum_prefix(std::span<const int> values, std::size_t count);

}  // namespace kata::s2_06