#pragma once
// =============================================================================
// s1_01 · const 正确性、初始化陷阱与隐式类型转换
//
// 你可以修改本文件和 exercise.cpp 中的任何实现细节，但请保持【对外 API 名称】不变：
// 裁判（tests.cpp / static_checks.cpp / compile_fail/*.cpp）依赖这些名字。
// =============================================================================

#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace kata::s1_01 {

// -----------------------------------------------------------------------------
// Part A：强类型虚拟寄存器编号
//   编译器后端到处都是"其实只是个整数"的 ID：虚拟寄存器号、栈槽号、基本块号……
//   强类型的意义在于：传错参数时让编译器报错，而不是在运行时算出一个错误的偏移。
// -----------------------------------------------------------------------------
class RegId {
public:
    static constexpr std::uint32_t kInvalid = 0xFFFF'FFFFu;

    constexpr RegId() = default;  // 默认构造 = 无效寄存器

    // TODO(A1): 任何 uint32_t（以及能隐式变成它的东西）都能悄悄变成 RegId。
    explicit constexpr RegId(std::uint32_t id) : id_{id} {}

    // TODO(A2): 本意只是支持 `if (reg)`，但现在 `reg + 1`、`int n = reg;` 也都能编译。
    explicit constexpr operator bool() const { return this->id_ != kInvalid; }

    // TODO(A3): 纯查询，却无法在 const RegId / constexpr RegId 上调用。
    constexpr std::uint32_t value() const { return id_; }

    friend constexpr bool operator==(RegId, RegId) = default;

private:
    std::uint32_t id_ = kInvalid;
};

// 第 reg 号虚拟寄存器溢出（spill）到栈帧时的字节偏移 = reg.value() * slot_bytes
std::uint32_t spill_offset(RegId reg, std::uint32_t slot_bytes);

// 把 regs 中每个寄存器都溢出后，溢出区的结束偏移 = max(spill_offset) + slot_bytes；regs 为空时为 0。
// TODO(A4): 结果不对。修好 A1/A2 之后，编译器会帮你指出原因。
std::uint32_t spill_area_end(const std::vector<RegId>& regs, std::uint32_t slot_bytes);

// -----------------------------------------------------------------------------
// Part B：深 const（deep const）与浅 const
//   常量池（constant pool）在 codegen 之后应该是只读的。
// -----------------------------------------------------------------------------
class ConstantPool {
public:
    explicit ConstantPool(std::size_t n) : data_{std::make_unique<std::int64_t[]>(n)}, size_{n} {}

    // TODO(B1): 拿着 const ConstantPool& 的人居然能改写常量。
    std::int64_t& at(std::size_t i) { return data_[i]; }
    const std::int64_t& at(std::size_t i) const { return data_[i]; }


    std::size_t size() const { return size_; }

private:
    std::unique_ptr<std::int64_t[]> data_;
    std::size_t size_;
};

// 只读统计：返回落在闭区间 [lo, hi] 之外的常量个数。不得修改常量池。
// TODO(B2): 调用之后常量池的内容变了。
std::size_t count_out_of_range(const ConstantPool& pool, std::int64_t lo, std::int64_t hi) ;

// -----------------------------------------------------------------------------
// Part C：初始化陷阱
// -----------------------------------------------------------------------------
inline constexpr int kNumLanes = 4;
inline constexpr int kLaneWidthBits = 32;

// 返回 SIMD 寄存器的 lane 宽度表：kNumLanes 条 lane，每条宽 kLaneWidthBits 位。
// TODO(C1): 返回的 vector 大小不对。
std::vector<int> make_lane_widths();

// 单个函数的编译统计。
// TODO(C2): 写 `InstrStats s;` 之后读取任何字段都是未定义行为。要求默认构造后两个字段均为 0。
struct InstrStats {
    std::uint32_t num_instrs{};
    std::uint32_t num_spills{};
};

// -----------------------------------------------------------------------------
// Part D：const 成员函数 + 内部缓存
// -----------------------------------------------------------------------------
class SymbolTable {
public:
    // 插入符号并返回其 id（从 0 开始递增）；重复插入返回已有 id。
    int add(std::string_view name);

    // 查找符号 id，不存在返回 -1。
    // 实现会缓存"最近一次查询"的结果；cache_hits() 返回缓存命中次数。
    // TODO(D1): 下面三个纯查询函数都无法通过 const SymbolTable& 调用。
    // TODO(D2): 缓存有时会返回过期结果。
    int lookup (std::string_view name) const;
    std::size_t size  () const;
    std::size_t cache_hits () const;

private:
    std::map<std::string, int, std::less<>> ids_;  // std::less<> 支持用 string_view 直接查找
    mutable std::string last_name_;
    mutable int last_id_ = -1;
    mutable bool has_cache_ = false;
    mutable std::size_t cache_hits_ = 0;
};

}  // namespace kata::s1_01
