# Stage 4 · M2：局部优化与语义验证

实现块内常量折叠、`x + 0` / `x * 1` 简化和基于反向活跃值的 DCE。自带有限步数参考解释器，固定程序优化前后输出逐字比较。

此 milestone 依赖 M1 的 IR 与 CFG。该教学实现限定 SSA 风格、单次定义值和有界执行，不是完整 LLVM IR verifier。

**追问**：DCE 如何处理副作用？LVN 的键如何规范化交换律？解释器与优化器的语义差分能覆盖哪些错误？

## 怎么检验

```bash
ctest --test-dir build/dev -R '^m2_local_optimization\.' --output-on-failure
```

- `local_optimization_preserves_interpreted_output` 对优化前后程序运行参考解释器并逐字比较输出，同时确认指令数减少。
- `branch_execution_matches_reference_result` 走 `br` 的真分支，检查控制流解释器选择目标块正确。
- `value_numbering_reuses_repeated_expression` 用未定义为常量的输入值重复同一块内表达式，检查第二次定义被别名化并由 DCE 删除。
- `dead_code_elimination_preserves_values_used_in_successor_blocks` 确认块间使用的 SSA 定义不会被误删。
- static check 检查解释器结果类型。固定样例是有限差分裁判，不构成所有程序语义等价证明，也未覆盖副作用指令。

## 结果反馈与完成判据

当前测试覆盖局部优化的主要路径，但 `exercise.cpp` 仍留有乘法常量折叠 TODO。现有固定样例可能全部通过而 TODO 仍未完成。完成题目必须处理 TODO，并按原 opcode 和输入构造一个乘法常量折叠的手工验证，不要因现有用例变绿就跳过它。

- `local_optimization_preserves_interpreted_output` 失败时先对照优化前后解释器输出，再定位是哪条改写改变了返回值。
- `branch_execution_matches_reference_result` 失败时追踪 `br` 条件值、目标 label 和解释器当前 BlockId。
- `value_numbering_reuses_repeated_expression` 失败时检查 LVN key 是否包含 opcode/规范化操作数，以及别名替换是否传到返回值。
- `dead_code_elimination_preserves_values_used_in_successor_blocks` 失败时追踪跨块 use-def 关系，避免删除仍被后继块使用的定义。
- `.static_checks` 失败时先看解释器签名是否仍返回 `std::string`。

完成时消除明确 TODO，所有现有 runtime/static 检查通过，固定样例优化前后输出相同，并能解释差分测试没有证明一般程序等价。

## 面试自测

1. 解释 DCE 的 use-def/活跃性依据，并说明跨块使用为何要求函数级 use 关系或数据流，而不能只看本块。
2. 说清 LVN value key 包含 opcode 和规范化 operand。哪些操作可交换，是否要处理常量左右顺序？
3. 给出常量折叠的输入、输出状态变化，并解释为什么必须在改写 opcode 前保存原 opcode。
4. 说明 `x+0`、`x*1` 等代数化简的前提。若加入浮点数、溢出或 poison 语义，哪些规则需要重新审查？
5. 解释参考解释器差分的可信边界、测试集设计和生成随机程序的可能方法。不能把样例通过说成形式化证明。
