#include "exercise.hpp"

#include <algorithm>
#include <cctype>
#include <numeric>

namespace kata::s1_03 {

std::size_t count_lines_with_prefix(std::string_view text, std::string_view prefix) {
    std::size_t count = 0;
    std::size_t pos = 0;
    while (pos < text.size()) {
        const std::size_t newline = text.find('\n', pos);
        const std::size_t end = newline == std::string_view::npos ? text.size() : newline;
        const std::string_view line = text.substr(pos, end - pos);
        const std::size_t first = line.find_first_not_of(" \t");
        if (first != std::string_view::npos && line.substr(first).starts_with(prefix)) ++count;
        if (newline == std::string_view::npos) break;
        pos = newline + 1;
    }
    return count;
}

std::string canonical_opcode(std::string_view raw) {
    const std::size_t first = raw.find_first_not_of(" \t");
    if (first == std::string_view::npos) return {};
    const std::size_t last = raw.find_last_not_of(" \t");
    std::string result{raw.substr(first, last - first + 1)};
    for (char& ch : result) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return result;
}

std::uint32_t StringInterner::intern(std::string_view s) {
    if (const auto it = index_.find(s); it != index_.end()) return it->second;
    const auto id = static_cast<std::uint32_t>(pool_.size());
    pool_.emplace_back(s);
    index_.emplace(std::string_view{pool_.back()}, id);
    return id;
}

std::string_view StringInterner::view(std::uint32_t id) const { return pool_.at(id); }

std::size_t StringInterner::size() const { return pool_.size(); }

std::span<const std::uint32_t> window(std::span<const std::uint32_t> regs, std::size_t start,
                                      std::size_t len) {
    if (start >= regs.size()) return {};
    return regs.subspan(start, std::min(len, regs.size() - start));
}

std::uint64_t sum(std::span<const std::uint32_t> xs) {
    return std::accumulate(xs.begin(), xs.end(), std::uint64_t{0});
}

}  // namespace kata::s1_03
