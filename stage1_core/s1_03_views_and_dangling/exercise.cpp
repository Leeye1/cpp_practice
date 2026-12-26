#include "exercise.hpp"

#include <cctype>
#include <numeric>
#include <string_view>
#include <stdexcept>

namespace kata::s1_03 {

// ---------------------------------- Part A ----------------------------------
std::size_t count_lines_with_prefix(std::string_view text, std::string_view prefix) {
    std::size_t count = 0;
    std::size_t pos = 0;
    while (pos < text.size()) {
        std::size_t end = text.find('\n', pos);
        if (end == std::string::npos) end = text.size();

        std::string_view line = std::string_view{text}.substr(pos, end - pos);
        const std::size_t first = line.find_first_not_of(" \t");
        if (first != std::string::npos && line.compare(first, prefix.size(), prefix) == 0) {
            ++count;
        }
        pos = end + 1;
    }
    return count;
}

// ---------------------------------- Part B ----------------------------------
namespace {

std::string to_lower(std::string_view s) {
    std::string out{s};
    for (char& c : out) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return out;
}

std::string_view trim(std::string_view s) {
    const std::size_t first = s.find_first_not_of(" \t");
    if (first == std::string_view::npos) return {};
    const std::size_t last = s.find_last_not_of(" \t");
    return s.substr(first, last - first + 1);
}

}  // namespace

std::string canonical_opcode(std::string_view raw) {
    return std::string{trim(to_lower(raw))};
}

// ---------------------------------- Part C ----------------------------------
std::uint32_t StringInterner::intern(std::string_view s) {
    if (const auto it = index_.find(s); it != index_.end()) return it->second;

    const auto id = static_cast<std::uint32_t>(pool_.size());
    pool_.emplace_back(s);
    index_.emplace(std::string_view{pool_.back()}, id);
    return id;
}

std::string_view StringInterner::view(std::uint32_t id) const { return pool_.at(id); }

std::size_t StringInterner::size() const { return pool_.size(); }

// ---------------------------------- Part D ----------------------------------
std::span<const std::uint32_t> window(std::span<const std::uint32_t> regs, std::size_t start,
                                      std::size_t len) {
    if(start > regs.size() ){
        return {};
    } else if(len > regs.size() - start){
        return regs.subspan(start, regs.size() - start);
    }
    return regs.subspan(start, len);
}

std::uint64_t sum(std::span<const std::uint32_t> xs) {
    return std::accumulate(xs.begin(), xs.end(), std::uint64_t{0});
}

}  // namespace kata::s1_03
