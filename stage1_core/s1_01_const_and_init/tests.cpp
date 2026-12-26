// 运行期裁判：只使用"修复前后都能编译"的写法；接口约束交给 static_checks 与 compile_fail。
#include "exercise.hpp"
#include "tracked.hpp"

#include <array>

using namespace kata::s1_01;

// ---------------------------------- Part A ----------------------------------
KATA_TEST(a_regid_basic_queries) {
    RegId r{3u};
    RegId invalid{};
    KATA_CHECK(static_cast<bool>(r));
    KATA_CHECK(!static_cast<bool>(invalid));
    KATA_CHECK_EQ(r.value(), 3u);
    KATA_CHECK(RegId{3u} == r);
}

KATA_TEST(a_spill_area_end_uses_register_numbers) {
    const std::vector<RegId> regs{RegId{3u}, RegId{7u}, RegId{1u}};
    KATA_CHECK_EQ(spill_area_end(regs, 4u), 32u);  // 7 * 4 + 4
    KATA_CHECK_EQ(spill_area_end(regs, 8u), 64u);  // 7 * 8 + 8
    KATA_CHECK_EQ(spill_area_end({}, 8u), 0u);
}

// ---------------------------------- Part B ----------------------------------
KATA_TEST(b_count_out_of_range_is_read_only) {
    constexpr std::array<std::int64_t, 5> kValues{-100, 0, 7, 70'000, 65'535};
    ConstantPool pool{kValues.size()};
    for (std::size_t i = 0; i < kValues.size(); ++i) pool.at(i) = kValues[i];

    KATA_CHECK_EQ(count_out_of_range(pool, 0, 65'535), 2u);
    for (std::size_t i = 0; i < kValues.size(); ++i) {
        KATA_CHECK_EQ(pool.at(i), kValues[i]);  // 只读统计不得修改常量池
    }
}

// ---------------------------------- Part C ----------------------------------
KATA_TEST(c_lane_widths_table) {
    const std::vector<int> widths = make_lane_widths();
    KATA_REQUIRE_EQ(widths.size(), static_cast<std::size_t>(kNumLanes));
    for (int w : widths) KATA_CHECK_EQ(w, kLaneWidthBits);
}

// ---------------------------------- Part D ----------------------------------
KATA_TEST(d_symbol_table_lookup_and_cache) {
    SymbolTable t;
    const int add_id = t.add("v_add_f32");
    const int mov_id = t.add("s_mov_b32");
    KATA_CHECK_EQ(add_id, 0);
    KATA_CHECK_EQ(mov_id, 1);
    KATA_CHECK_EQ(t.add("v_add_f32"), add_id);
    KATA_CHECK_EQ(t.size(), 2u);

    KATA_CHECK_EQ(t.lookup("s_mov_b32"), mov_id);  // miss
    KATA_CHECK_EQ(t.lookup("s_mov_b32"), mov_id);  // hit
    KATA_CHECK_EQ(t.lookup("v_add_f32"), add_id);  // miss
    KATA_CHECK_EQ(t.lookup("missing"), -1);        // miss
    KATA_CHECK_EQ(t.cache_hits(), 1u);
}

KATA_TEST(d_symbol_table_cache_never_goes_stale) {
    SymbolTable t;
    t.add("s_waitcnt");
    KATA_CHECK_EQ(t.lookup("late_bound_kernel_arg"), -1);
    const int id = t.add("late_bound_kernel_arg");
    KATA_CHECK_EQ(t.lookup("late_bound_kernel_arg"), id);  // 刚插入的符号必须能查到
    KATA_CHECK_EQ(t.lookup("late_bound_kernel_arg"), id);
}

KATA_MAIN();
