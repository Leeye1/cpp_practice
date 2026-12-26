#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace kata::s1_01 {

class RegId {
public:
    static constexpr std::uint32_t kInvalid = 0xFFFF'FFFFu;

    constexpr RegId() = default;
    explicit constexpr RegId(std::uint32_t id) noexcept : id_{id} {}
    explicit constexpr operator bool() const noexcept { return id_ != kInvalid; }
    [[nodiscard]] constexpr std::uint32_t value() const noexcept { return id_; }

    friend constexpr bool operator==(RegId, RegId) = default;

private:
    std::uint32_t id_ = kInvalid;
};

std::uint32_t spill_offset(RegId reg, std::uint32_t slot_bytes);
std::uint32_t spill_area_end(const std::vector<RegId>& regs, std::uint32_t slot_bytes);

class ConstantPool {
public:
    explicit ConstantPool(std::size_t n) : data_{std::make_unique<std::int64_t[]>(n)}, size_{n} {}

    std::int64_t& at(std::size_t i) { return data_[i]; }
    const std::int64_t& at(std::size_t i) const { return data_[i]; }
    [[nodiscard]] std::size_t size() const noexcept { return size_; }

private:
    std::unique_ptr<std::int64_t[]> data_;
    std::size_t size_;
};

std::size_t count_out_of_range(const ConstantPool& pool, std::int64_t lo, std::int64_t hi);

inline constexpr int kNumLanes = 4;
inline constexpr int kLaneWidthBits = 32;
std::vector<int> make_lane_widths();

struct InstrStats {
    std::uint32_t num_instrs = 0;
    std::uint32_t num_spills = 0;
};

class SymbolTable {
public:
    int add(std::string_view name);
    [[nodiscard]] int lookup(std::string_view name) const;
    [[nodiscard]] std::size_t size() const noexcept;
    [[nodiscard]] std::size_t cache_hits() const noexcept;

private:
    std::map<std::string, int, std::less<>> ids_;
    mutable std::string last_name_;
    mutable int last_id_ = -1;
    mutable bool has_cache_ = false;
    mutable std::size_t cache_hits_ = 0;
};

}  // namespace kata::s1_01
