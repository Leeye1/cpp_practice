// 编译失败裁判（A2）：见 regid_from_integer.cpp 顶部说明。不要修改本文件。
#include "exercise.hpp"

void kata_compile_probe() {
    const kata::s1_01::RegId r{1u};
    [[maybe_unused]] const bool valid = static_cast<bool>(r);  // ✅ 显式转换
    if (r) {                                                    // ✅ 上下文转换
    }
#ifdef KATA_COMPILE_FAIL
    [[maybe_unused]] const int n = r + 1;  // ❌ 修复后必须编译失败：寄存器号不是整数
#endif
}
