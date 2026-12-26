# Stage 4 · M3：迭代数据流与支配关系

复用 Stage 3 BitSet，使用反向迭代实现 liveness 方程，并以前驱交集迭代计算支配集合。节点按整数索引表示。

当前输入为显式 use/def/pred/succ 图，不自动从 IR 指令抽取。可达性应先由入口 CFG 清理。扩展练习可从支配集合抽取 immediate dominator 并构造树。

追问：为什么数据流迭代会收敛？支配关系怎样用于 SSA 构造或循环识别？

## 怎么检验

```bash
ctest --test-dir build/dev -R '^m3_dataflow\.' --output-on-failure
```

- `worklist_equations_converge_for_liveness` 用三块 CFG 检查 successor live-in 并集进入 live-out，再应用 `IN = USE ∪ (OUT − DEF)`。
- `dominator_sets_intersect_predecessor_paths` 用菱形 CFG 检查入口支配汇合点，但单一路径分支不支配汇合点。
- static check 验证分析集合实际使用 Stage 3 BitSet。当前算法是重复扫描到固定点，不是队列优化的 worklist 实现，README 中的“迭代数据流”指固定点算法。
- 当前测试图的 preds/succs 由测试手动给定，没有验证双向边一致或自动从 M1 Function 建图。

## 面试自测

1. 把 liveness 两个方程写出来，分别解释 use/def 集合和 successor/predecessor 方向。
2. 用菱形图逐轮列出 live-in/live-out，解释为什么有限 BitSet 上单调迭代会收敛。
3. 支配定义是“从入口到 B 的每条路径都经过 A”。用测试图判断每个节点对，并推导交集步骤。
4. 分析朴素重复扫描的上界与 worklist 优化思路，说明哪些节点变化后需要重新入队。
5. 说明支配树和 dominance frontier 如何服务 SSA phi 插入，当前 M3 为什么还没有实现 immediate dominator tree。
