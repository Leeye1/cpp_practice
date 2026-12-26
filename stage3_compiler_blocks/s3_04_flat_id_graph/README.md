# s3_04 · 连续图与整数 ID

图节点以连续整数 ID 表示，邻接表存放于 vector。实现 Kahn 拓扑排序并在存在环时报告错误。

追问：时间/空间复杂度是什么？ID 图如何减少悬垂指针与碎片？节点删除后如何避免 ID 误用？

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s3_04_flat_id_graph\.' --output-on-failure
```

- `topological_sort_and_cycle_detection` 先建三节点 DAG，要求输出包含三个节点，再加入回边，要求抛 `logic_error`。
- static check 锁定 `BlockId` 为 `size_t`。当前裁判没有要求唯一拓扑序，因为多个合法 DAG 可以有多个序。
- 额外可测非法 ID、重复边、空图和多组件图。当前 Kahn 实现把重复边按重复入度/出度配对处理。

## 结果反馈与完成判据

题面已有拓扑排序和环检测实现，没有待修复 TODO。现有测试通过后，任务重点是手算图状态并识别当前裁判未覆盖的图形。

- `topological_sort_and_cycle_detection` 失败时先核对初始入度、零入度队列推进和每条出边对入度的扣减。
- `.static_checks` 失败时检查 `BlockId` 的公开别名是否仍为 `std::size_t`。
- 若扩展非法 ID 或重复边场景，确认异常在访问邻接表前触发，避免把越界 Sanitizer 报告当作预期环检测结果。

完成时现有测试通过，能说明 DAG 输出为何合法以及剩余入度为何表示环。当前检查不要求唯一拓扑序，也没有覆盖所有非法 ID 和多组件情况。

## 面试自测

1. 口述 Kahn 算法的入度初始化、队列推进和环检测条件。
2. 分析时间复杂度 O(V+E)，并说明邻接表与连续节点表各自占用的空间。
3. 比较节点指针图与整数 ID 图在删除、序列化、移动 vector、cache locality 和引用稳定性上的取舍。
4. 若节点删除后 ID 可能复用，提出 generation counter 或 tombstone 方案，避免旧 handle 指向新节点。
5. 给出拓扑排序在编译器中的一个用途，并说明环在 SSA/依赖图中可能表示什么。
