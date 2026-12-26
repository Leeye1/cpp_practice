# Stage 4 · M1：IR 表示与 CFG

输入语法每行一条指令，基本块以 `label:` 开始。支持 `%x = const N`, `%x = add|sub|mul A B`, `br COND yes no`, `jmp label`, `ret VALUE`。操作数为 `%name` 或整数文本。当前教学切片不含 phi，后续扩展需为 CFG 边定义前驱相关值。

完成解析、CFG 前驱/后继、不可达块删除和 DOT 导出。Bril JSON 可在 parser 边界另加适配器。

追问：终结指令约束是什么？CFG 构建复杂度如何？整数 ID 比稳定裸指针有哪些生命周期优势？

## 怎么检验

```bash
ctest --test-dir build/dev -R '^m1_ir_cfg\.' --output-on-failure
```

- `parser_builds_cfg_drops_unreachable_and_exports_dot` 解析三个带标签块，检查 CFG 后删除从入口不可达的 `dead` 块，再检查剩余块数和 DOT 边文本。
- static check 确认 Function 可移动，便于解析结果返回和容器重排。
- 测试没有验证完整语法错误诊断、重复标签、缺失终结指令、phi 或 Bril JSON。输入语法和支持范围以本 README 为准。

## 结果反馈与完成判据

题面已包含解析、CFG 构建、不可达块清理和 DOT 导出实现。若首次运行全绿，先验证测试输入对应的块和边，再检查 README 明确列出的未支持情况，不需要强行改动解析器。

- `parser_builds_cfg_drops_unreachable_and_exports_dot` 失败时依次检查 label 到 BlockId 的解析、terminator 目标、前驱/后继构建、从入口可达性和 DOT 边名。
- `.static_checks` 失败时检查 `Function` 的值语义和移动构造声明。
- 如果只检查块数通过但 DOT 断言失败，逐条打印/阅读 CFG 边，确认删除后前驱和后继已重建。

完成时现有 runtime/static 检查通过，并能手算输入中入口、dead 和 exit 的控制流关系。该检查不证明完整语法诊断或 phi/Bril 支持。

## 面试自测

1. 不看实现，写出文本行到 Instruction 的解析流程。说明 label 到 BlockId 映射为什么适合分两遍建立。
2. 对每种 terminator 说明 CFG 出边数量和目标校验。解释为什么基本块内部通常不能在 terminator 后继续执行普通指令。
3. 手算 DFS/BFS 可达性与 CFG 构建复杂度，说明不可达块删除后为何必须重建前驱/后继索引。
4. 展示一段 dot 输出并解释每个节点/边代表什么。说明测试查找子串不能替代独立 DOT parser 校验。
5. 说出当前不支持 phi 的理由，并描述 phi incoming 值必须与 predecessor edge 绑定，而不能只按块内普通指令解析。
