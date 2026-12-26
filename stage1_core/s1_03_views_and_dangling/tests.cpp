// 运行期裁判：AllocProbe（零分配）+ ASan/UBSan（悬垂 / 越界）。不要修改本文件。
#include "exercise.hpp"
#include "alloc_probe.hpp"  // 替换全局 operator new：只能在这一个 .cpp 里包含
#include "tracked.hpp"

#include <array>
#include <string>
#include <vector>

using namespace kata::s1_03;

// ---------------------------------- Part A ----------------------------------
// 每一行都长于 15 个字符：libstdc++/libc++ 的 SSO（短字符串优化）装不下，拷贝必然触发堆分配。
static constexpr const char* kListing =
    "    v_mad_u64_u32_extended v[0:1], s[2:3], v2, 0\n"
    "    s_waitcnt_vmcnt_lgkmcnt vmcnt(0) lgkmcnt(0)\n"
    "\tv_mad_u64_u32_extended v[4:5], s[6:7], v6, 0\n"
    "    global_store_dwordx4 v[8:9], v[10:13], off\n"
    "v_mad_u64_u32_extended v[14:15], s[2:3], v16, 0\n"
    "    s_endpgm_with_a_long_comment_suffix";

KATA_TEST(a_count_lines_with_prefix_is_correct) {
    KATA_CHECK_EQ(count_lines_with_prefix(kListing, "v_mad_u64_u32_extended"), 3u);
    KATA_CHECK_EQ(count_lines_with_prefix(kListing, "s_waitcnt_vmcnt_lgkmcnt"), 1u);
    KATA_CHECK_EQ(count_lines_with_prefix(kListing, "global_load_dwordx4_xx"), 0u);
    KATA_CHECK_EQ(count_lines_with_prefix("", "anything_longer_than_sso"), 0u);
}

KATA_TEST(a_count_lines_with_prefix_allocates_nothing) {
    const kata::AllocProbe probe;
    const std::size_t n = count_lines_with_prefix(kListing, "v_mad_u64_u32_extended");
    const long allocations = probe.allocations();  // 先取值，再断言（断言失败时自己也会分配）
    KATA_CHECK_EQ(n, 3u);
    KATA_CHECK_EQ(allocations, 0);
}

// ---------------------------------- Part B ----------------------------------
KATA_TEST(b_canonical_opcode_result_outlives_the_call) {
    const std::string long_name{canonical_opcode("   V_MAD_U64_U32_EXTENDED_E64   ")};
    KATA_CHECK_EQ(long_name, "v_mad_u64_u32_extended_e64");

    const std::string short_name{canonical_opcode("\tS_NOP ")};
    KATA_CHECK_EQ(short_name, "s_nop");

    const std::string empty{canonical_opcode("    ")};
    KATA_CHECK(empty.empty());
}

// ---------------------------------- Part C ----------------------------------
KATA_TEST(c_interner_views_stay_valid_while_growing) {
    StringInterner interner;
    const std::uint32_t first = interner.intern("r0");
    const std::string_view first_view = interner.view(first);

    std::vector<std::uint32_t> ids;
    for (int i = 0; i < 200; ++i) ids.push_back(interner.intern("r" + std::to_string(i)));

    KATA_CHECK_EQ(interner.size(), 200u);
    KATA_CHECK_EQ(ids.front(), first);
    KATA_CHECK_EQ(first_view, "r0");  // 很早之前拿到的视图必须仍然有效
}

KATA_TEST(c_interner_reinterning_returns_same_id) {
    StringInterner interner;
    std::vector<std::uint32_t> ids;
    for (int i = 0; i < 200; ++i) ids.push_back(interner.intern("v" + std::to_string(i)));
    for (int i = 0; i < 200; ++i) {
        const std::string name = "v" + std::to_string(i);
        KATA_CHECK_EQ(interner.intern(name), ids[static_cast<std::size_t>(i)]);
        KATA_CHECK_EQ(interner.view(ids[static_cast<std::size_t>(i)]), name);
    }
    KATA_CHECK_EQ(interner.size(), 200u);
}

// ---------------------------------- Part D ----------------------------------
KATA_TEST(d_window_clamps_to_bounds) {
    const std::vector<std::uint32_t> regs{1, 2, 3, 4, 5, 6, 7, 8};
    KATA_CHECK_EQ(window(regs, 2, 3).size(), 3u);
    KATA_CHECK_EQ(sum(window(regs, 2, 3)), 12u);

    KATA_CHECK_EQ(window(regs, 6, 4).size(), 2u);
    KATA_CHECK_EQ(sum(window(regs, 6, 4)), 15u);

    KATA_CHECK(window(regs, 8, 1).empty());
    KATA_CHECK(window(regs, 100, 1).empty());
}

KATA_TEST(d_span_accepts_any_contiguous_storage) {
    const std::array<std::uint32_t, 4> arr{10, 20, 30, 40};
    const std::uint32_t raw[] = {1, 1, 2, 3, 5};
    KATA_CHECK_EQ(sum(window(arr, 1, 2)), 50u);
    KATA_CHECK_EQ(sum(window(raw, 3, 10)), 8u);
}

KATA_MAIN();
