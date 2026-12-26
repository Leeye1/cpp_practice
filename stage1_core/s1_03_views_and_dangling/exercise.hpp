#pragma once
// =============================================================================
// s1_03 · string_view / span：零拷贝传参与悬垂视图（Fix-it）
//
// 初始代码可以零警告编译，但运行期会被 ASan 抓到。你的任务是找到根因并修复，
// 直到 tests 在 ASan + UBSan 下零报错通过。保持对外函数/类名不变；
// 返回类型、参数类型、私有成员可以按需要修改。
// =============================================================================

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace kata::s1_03 {

// -----------------------------------------------------------------------------
// Part A：零拷贝传参
//   统计 text 中"去掉行首空白后以 prefix 开头"的行数（行以 '\n' 分隔）。
//   调用方经常直接传字符串字面量或别的 buffer 里的一段文本。
// TODO(A): 测试要求整个调用过程【零次】堆分配。
// -----------------------------------------------------------------------------
std::size_t count_lines_with_prefix(const std::string& text, const std::string& prefix);

// -----------------------------------------------------------------------------
// Part B：返回值的生命周期
//   规范化一个 opcode：去掉首尾空白，并转成小写。例如 "  V_ADD_F32  " -> "v_add_f32"
// TODO(B): ASan 报 heap-use-after-free / stack-use-after-return。
// -----------------------------------------------------------------------------
std::string_view canonical_opcode(std::string_view raw);

// -----------------------------------------------------------------------------
// Part C：字符串驻留（interning）
//   编译器里每个标识符只存一份，之后用 32 位 id 代替字符串比较。
//   约定：view(id) 返回的视图在 StringInterner 的整个生命周期内都有效。
// TODO(C): 驻留一批短名字之后，旧视图和内部索引都悬垂了。
// -----------------------------------------------------------------------------
class StringInterner {
public:
    std::uint32_t intern(std::string_view s);
    std::string_view view(std::uint32_t id) const;
    std::size_t size() const;

private:
    std::vector<std::string> pool_;
    std::unordered_map<std::string_view, std::uint32_t> index_;  // key 指向 pool_ 中的字符
};

// -----------------------------------------------------------------------------
// Part D：span 不做边界检查
//   返回 regs[start, start + len) 的视图；超出范围的部分被截断，start 越界时返回空视图。
// TODO(D): ASan 报 heap-buffer-overflow。
// -----------------------------------------------------------------------------
std::span<const std::uint32_t> window(std::span<const std::uint32_t> regs, std::size_t start,
                                      std::size_t len);

std::uint64_t sum(std::span<const std::uint32_t> xs);

}  // namespace kata::s1_03
