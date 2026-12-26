# s1_03 · 视图与悬垂

**一句话目标**：选择不拥有数据的视图接口时，证明视图的边界和存储生命周期仍然有效。

## 练习范围

修复零拷贝文本扫描、规范化字符串的返回生命周期、字符串驻留增长时的稳定性，以及 `span` 子窗口边界。不要把 `string_view` 当作拥有字符串的容器。

## 裁判

运行期裁判包含全局分配计数探针，要求扫描过程零次堆分配。ASan/UBSan 检查悬垂视图和越界窗口。参考实现的返回所有权和驻留存储各自采用适合的生命周期策略。

## 旧书条款 → 现代 C++20 替代写法

已核验的《A Tour of C++》§15.2 涉及 `span`、`string_view` 与 dangling 风险。C++20 中以 `std::span<const T>` 和 `std::string_view` 表示借用范围，但返回数据前必须确认其所有者活得足够久；需要新结果时返回 `std::string`。旧式手工指针加长度接口可以升级为 span，但 span 本身不拥有数据，也不做边界检查。

## 面试关注点

能区分零拷贝的接口开销与存储所有权，说明 `vector<string>` 扩容、短字符串优化和字符串驻留索引为什么可能使既有 view 失效。

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s1_03_views_and_dangling\.' --output-on-failure
```

- `a_count_lines_with_prefix_is_correct` 覆盖多次匹配、空输入和不存在的前缀。
- `a_count_lines_with_prefix_allocates_nothing` 用分配计数探针确认扫描过程没有堆分配。
- `b_canonical_opcode_result_outlives_the_call` 检查长短名称返回后仍可读取，避免返回指向局部字符串的 view。
- `c_interner_views_stay_valid_while_growing` 扩容 intern 表后再检查早期 view；`c_interner_reinterning_returns_same_id` 检查同一内容重复 intern 的 ID 稳定。
- 两个 `d_*` 用例检查 clamp 后的 span 窗口边界、求和结果，以及数组/原始连续存储都可作为输入。
- 错误的悬垂和边界访问由 Sanitizer 或断言暴露。Sanitizer 未报错本身不等于生命周期正确，仍需证明 owner 的存活期覆盖 view 使用期。

## 结果反馈与完成判据

本题初次运行可能同时出现分配次数不符、runtime 断言和 Sanitizer 报告。一次 sanitizer 报告就可能中止该测试程序，先处理最早的内存错误，再重跑看后续结果。

- `a_count_lines_with_prefix_allocates_nothing` 失败时检查扫描循环内的临时字符串、容器扩容和隐式拥有型转换。
- `b_canonical_opcode_result_outlives_the_call` 失败或报告 use-after-scope 时，检查返回 view 的底层字符串由谁拥有以及 owner 的销毁时间。
- `c_interner_*` 失败时分别检查字符串数据是否在增长时搬迁，以及旧 miss/重复插入是否影响 ID 与 view 稳定性。
- `d_*` 失败时检查 span 长度是否在构造前 clamp，且求和是否只访问窗口内元素。

完成时所有用例通过、分配计数符合要求且没有 Sanitizer 报告。通过只能说明固定输入覆盖路径正常，仍需自行证明 owner 生命周期和 view 使用范围匹配。

## 面试自测

1. 画出 `string_view`/`span` 与底层 owner 的生命周期时间线，指出哪一条返回路径会悬垂。
2. 对比返回 `string_view`、返回 `string`、返回 interner ID 的成本、语义和失效条件。
3. 解释 `span` 为何能保留连续范围接口但不拥有内存，也不负责自动边界校验。
4. 口述 vector 扩容与 SSO 对 string view 的影响，并给出设计稳定 intern view 的一种存储布局。
5. 解释分配计数裁判能发现什么，为什么它不能代替正确性或性能 benchmark。
