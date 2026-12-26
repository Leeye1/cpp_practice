// 编译失败裁判（B1）：见 regid_from_integer.cpp 顶部说明。不要修改本文件。
#include "exercise.hpp"

void kata_compile_probe() {
    kata::s1_01::ConstantPool pool{4};
    pool.at(0) = 42;  // ✅ 非 const 对象可写

    const kata::s1_01::ConstantPool& ro = pool;
    [[maybe_unused]] const std::int64_t v = ro.at(0);  // ✅ const 对象可读
#ifdef KATA_COMPILE_FAIL
    ro.at(1) = 7;  // ❌ 修复后必须编译失败：只读视图不能写
#endif
}
