#include "exercise.hpp"

#include <algorithm>

namespace kata::s1_01 {

std::uint32_t spill_offset(RegId reg, std::uint32_t slot_bytes) {
    return reg.value() * slot_bytes;
}

std::uint32_t spill_area_end(const std::vector<RegId>& regs, std::uint32_t slot_bytes) {
    std::uint32_t end = 0;
    for (RegId reg : regs) {
        end = std::max(end, spill_offset(reg, slot_bytes) + slot_bytes);
    }
    return end;
}

std::size_t count_out_of_range(const ConstantPool& pool, std::int64_t lo, std::int64_t hi) {
    std::size_t count = 0;
    for (std::size_t i = 0; i < pool.size(); ++i) {
        const std::int64_t value = pool.at(i);
        if (value < lo || value > hi) ++count;
    }
    return count;
}

std::vector<int> make_lane_widths() {
    return std::vector<int>(static_cast<std::size_t>(kNumLanes), kLaneWidthBits);
}

int SymbolTable::add(std::string_view name) {
    const int next_id = static_cast<int>(ids_.size());
    const auto [it, inserted] = ids_.try_emplace(std::string{name}, next_id);
    if (inserted && has_cache_ && last_name_ == name) {
        last_id_ = it->second;
    }
    return it->second;
}

int SymbolTable::lookup(std::string_view name) const {
    if (has_cache_ && name == last_name_) {
        ++cache_hits_;
        return last_id_;
    }
    const auto it = ids_.find(name);
    last_name_.assign(name);
    last_id_ = (it == ids_.end()) ? -1 : it->second;
    has_cache_ = true;
    return last_id_;
}

std::size_t SymbolTable::size() const noexcept { return ids_.size(); }

std::size_t SymbolTable::cache_hits() const noexcept { return cache_hits_; }

}  // namespace kata::s1_01
