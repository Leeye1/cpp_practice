# s2_06 · DSA 与代码审查

将偶数和奇数稳定分组，再分别升序排序；审查一个前缀求和函数，先验证边界再访问输入。

裁判检查空/常规输入和越界错误。完成后口述时间复杂度（本参考方案 O(n log n)）与空间复杂度 O(n)，并指出越界访问根因及按值/按引用传参的成本。

**C++20**：范围用 `std::span<const int>` 表达非拥有连续视图，调用方仍负责生命周期。面试追问包括栈数组边界、稳定分区与拓扑排序的数据结构选择。

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s2_06_dsa_and_code_review\.' --output-on-failure
```

- `evens_then_odds_each_sorted` 检查偶数在前、奇数在后，且两个分区各自升序。
- `prefix_checks_stack_boundary_before_access` 检查有效前缀和，并传入大于 span 长度的 count。题面应被 ASan 报 stack-buffer-overflow，修复版必须在访问前抛 `out_of_range`。
- static check 确认公开接口返回 int。结果测试不会替你证明算法复杂度，复杂度需自行解释。

## 结果反馈与完成判据

题面可能先通过分组排序和静态返回类型检查，但前缀计数超过输入长度时会越界。runtime 测试触发 Sanitizer 时，优先处理越界，不要把异常断言失败与内存报告当作两个无关问题。

- `evens_then_odds_each_sorted` 失败时分别核对偶数分区、奇数分区和各自排序，不要只比较元素总数。
- `prefix_checks_stack_boundary_before_access` 报 stack-buffer-overflow 时，在循环访问前验证 `count <= values.size()`，并让越界请求按题目约定报告。
- `.static_checks` 失败时检查公开签名，不要改测试来放宽返回类型。

完成时两项 runtime 和 static 检查通过且无 Sanitizer 报告。复杂度必须由你解释，固定样例通过不能证明算法在大输入上的复杂度。

## 面试自测

1. 说清参考分组排序方案的时间复杂度 O(n log n) 和额外空间 O(n)，并拆分 stable_partition 与两次 sort 的成本。
2. 给出一个 O(n) 两指针分区思路，再讨论它是否稳定，以及是否仍需分别排序。
3. 逐行审查前缀求和，指出越界根因、越界发生前应检查的条件和边界等于 size 时的含义。
4. 比较传 `std::span<const int>`、`const vector<int>&` 和按值 `vector<int>` 的复制成本、适用范围及生命周期责任。
5. 做 5 分钟白板练习：先复述输入/输出，再给算法、复杂度、两个边界测试和 sanitizer 能捕获的错误。
