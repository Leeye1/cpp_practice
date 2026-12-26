# s1_01 · const 与初始化

**一句话目标**：让寄存器 ID、常量池和符号表的接口表达出正确的类型边界与只读语义。

## 练习范围

题目包括强类型 ID、初始化默认值、常量池深 const、只读查询和可变缓存。保持题目给出的 API 名称，修复 TODO。

## 裁判

- 运行测试检查溢出偏移、lane 表、缓存和只读行为。
- `static_assert` 检查显式构造、显式布尔转换、const 查询和默认初始化。
- 独立 compile-fail probe 检查整数到 ID、ID 算术和 const 常量池写入必须无法编译。

## 旧书条款 → 现代 C++20 替代写法

已核验的《Effective Modern C++》Item 7 关注圆括号与花括号初始化的差别。练习中的类型边界按 C++20 写为 `explicit` 构造函数和 `explicit operator bool`，查询函数使用 `const`，不依赖隐式数值转换。这里只借鉴概念，不把旧书中的初始化示例当作项目接口规范。

《A Tour of C++》中关于显式构造、const 成员函数和初始化的对应概念可用于复习。此题不需要旧式 typedef、异常规范或裸指针资源管理。

## 面试关注点

能解释 `const T&` 能限制什么、为什么 `unique_ptr<T[]>` 的 const 成员需要 const/non-const 重载，以及 `mutable` 缓存如何保持逻辑只读。进一步说明强类型 ID 如何阻止把字节偏移和寄存器编号混用。

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s1_01_const_and_init\.' --output-on-failure
```

- `a_regid_basic_queries` 检查 ID 的有效状态、数值读取和相等比较。
- `a_spill_area_end_uses_register_numbers` 检查 spill 区按寄存器数量和每个寄存器字节数计算，并覆盖空表。
- `b_count_out_of_range_is_read_only` 检查范围外常量统计结果，并逐项确认常量池未被改写。
- `c_lane_widths_table` 检查表项数量和每个 lane 宽度。
- 两个 `d_symbol_table_*` 用例分别检查 cache miss/hit 计数、插入后旧 miss 不会污染新查找。
- `static_checks.cpp` 检查构造可用但转换显式、const 查询签名、字段类型和默认零初始化。`compile_fail/` 中三个 probe 分别验证整数不能隐式成为 RegId、RegId 不能参与数值/布尔误用、const 常量池不能写入。CTests 有对应 control 目标，control 必须先编译成功。

## 结果反馈与完成判据

初次运行时，TODO 对应的 runtime 或 static 检查可能失败。三个 compile-fail probe 在题面模式下只要 control 编译成功、probe 编译失败，CTest 就会显示通过，这是预期结果。

- `a_*` 失败时先核对 `RegId` 有效性和 spill 区单位，检查数量与字节数是否在正确单位下计算。
- `b_*` 失败时检查常量池读取是否只读，以及 const 查询是否误用了可写访问。
- `c_lane_widths_table` 失败时对照每个 lane 的表项和索引，不要只改表长度。
- `d_symbol_table_*` 失败时分别追踪 miss/hit 计数与插入后的缓存失效路径。
- `.static_checks` 失败时先读编译器指出的断言，再看 `exercise.hpp` 中构造、转换、const 和默认成员初始化。
- compile-fail 的 control 失败表示 probe 不能作证。control 通过而 probe 未通过，表示被禁止的表达式仍可编译。

完成时该题所有 runtime、static、compile-fail 检查通过，且能解释每个 probe 的非法表达式为何被接口拒绝。当前裁判不证明任意 SymbolTable 使用模式都无缓存失效问题。

## 面试自测

1. 用 2 分钟追踪 `RegId{3}`、`if (id)` 和 `int n = id` 各自是否允许，并指出由哪个 `explicit`/访问器决定。
2. 解释初始化列表、圆括号和默认成员初始化器的区别，给一个会触发窄化或意外默认值的例子。
3. 说明 spill 区的单位是什么，为什么寄存器编号与字节偏移使用不同强类型能挡住接口错误。
4. 解释 mutable cache 为什么仍可用于 const 查找，并给出缓存失效条件。最后说清这组 runtime、static 和 compile-fail 裁判各自能证明什么、不能证明什么。
