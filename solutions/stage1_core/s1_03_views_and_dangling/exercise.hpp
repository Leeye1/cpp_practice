#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>

namespace kata::s1_03 {

std::size_t count_lines_with_prefix(std::string_view text, std::string_view prefix);
std::string canonical_opcode(std::string_view raw);

class StringInterner {
public:
    std::uint32_t intern(std::string_view s);
    std::string_view view(std::uint32_t id) const;
    std::size_t size() const;

private:
    std::deque<std::string> pool_;
    std::unordered_map<std::string_view, std::uint32_t> index_;
};

std::span<const std::uint32_t> window(std::span<const std::uint32_t> regs, std::size_t start,
                                      std::size_t len);
std::uint64_t sum(std::span<const std::uint32_t> xs);

}  // namespace kata::s1_03
