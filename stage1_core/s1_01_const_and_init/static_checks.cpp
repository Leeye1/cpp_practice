// 编译期裁判：本文件必须能【编译通过】。
// 初始状态下这里的 static_assert 会失败 —— 这是题目的一部分，不要修改本文件。
#include "exercise.hpp"

#include <concepts>
#include <type_traits>
#include <utility>

using namespace kata::s1_01;

// ---------------------------------- Part A ----------------------------------
static_assert(std::is_constructible_v<RegId, std::uint32_t>,
              "A1: 仍然必须能显式构造 RegId{n}");
static_assert(!std::is_convertible_v<std::uint32_t, RegId>,
              "A1: uint32_t 不应能隐式转换为 RegId");
static_assert(!std::is_convertible_v<int, RegId>, "A1: int 不应能隐式转换为 RegId");

static_assert(std::is_constructible_v<bool, RegId>,
              "A2: 仍然必须支持 static_cast<bool>(reg) / if (reg)");
static_assert(!std::is_convertible_v<RegId, bool>, "A2: RegId 不应能隐式转换为 bool");
static_assert(!std::is_convertible_v<RegId, std::uint32_t>,
              "A2: RegId 不应能（经由 bool）隐式转换为整数");

template <class T>
concept ConstQueryableId = requires(const T& r) {
    { r.value() } -> std::same_as<std::uint32_t>;
};
static_assert(ConstQueryableId<RegId>, "A3: value() 必须能在 const RegId 上调用");

// ---------------------------------- Part B ----------------------------------
static_assert(std::is_same_v<decltype(std::declval<const ConstantPool&>().at(0)),
                             const std::int64_t&>,
              "B1: 通过 const ConstantPool& 调用 at() 必须得到 const std::int64_t&");
static_assert(std::is_same_v<decltype(std::declval<ConstantPool&>().at(0)), std::int64_t&>,
              "B1: 非 const 的 ConstantPool 仍然必须可写");

// ---------------------------------- Part C ----------------------------------
static_assert(std::is_same_v<decltype(InstrStats::num_instrs), std::uint32_t> &&
                  std::is_same_v<decltype(InstrStats::num_spills), std::uint32_t>,
              "C2: 保持字段名与类型不变");

// 常量求值器是一个"UB 探测器"：在 constexpr 求值中读取未初始化的成员是编译错误。
consteval bool default_initialized_stats_are_zero() {
    InstrStats s;  // 注意：这里是"默认初始化"，不是 InstrStats s{}
    return s.num_instrs == 0 && s.num_spills == 0;
}
static_assert(default_initialized_stats_are_zero(),
              "C2: `InstrStats s;` 之后两个字段都必须是 0");

// ---------------------------------- Part D ----------------------------------
template <class T>
concept ConstQueryableTable = requires(const T& t, std::string_view name) {
    { t.lookup(name) } -> std::same_as<int>;
    { t.size() } -> std::same_as<std::size_t>;
    { t.cache_hits() } -> std::same_as<std::size_t>;
};
static_assert(ConstQueryableTable<SymbolTable>,
              "D1: lookup/size/cache_hits 必须能通过 const SymbolTable& 调用");
