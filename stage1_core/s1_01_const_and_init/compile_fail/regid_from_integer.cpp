// 编译失败裁判（A1）
//   不定义 KATA_COMPILE_FAIL：必须编译成功（control，证明本文件其余部分没问题）
//   定义   KATA_COMPILE_FAIL：必须编译失败（probe）
// 不要修改本文件。
#include "exercise.hpp"

namespace {
void take_reg(kata::s1_01::RegId) {}
}  // namespace

void kata_compile_probe() {
    take_reg(kata::s1_01::RegId{7u});  // ✅ 显式构造：永远合法
#ifdef KATA_COMPILE_FAIL
    take_reg(7u);  // ❌ 修复后必须编译失败：整数不能冒充寄存器号
#endif
}
