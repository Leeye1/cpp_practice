# Stage 4 · M4：GPU uniformity 扩展

实现 uniform/divergent 值状态、发散 `thread_id` 源、常量算术传播、phi incoming 值合并和活跃值峰值统计。测试覆盖不同常量在发散控制下汇合为 Divergent。

这是 GPU 概念练习层，不会从 CFG 自动构造后支配树或控制依赖，也不支持嵌套分支的结构分析。进阶工作是由 M3 CFG 计算 post-dominator/IPDOM 与控制依赖，再将控制状态传入 phi 合并。SSA 级活跃值只是物理寄存器压力的粗糙代理，不能直接等同于真实硬件 Occupancy。

## 怎么检验

```bash
ctest --test-dir build/dev -R '^m4_uniformity\.' --output-on-failure
```

- `divergent_thread_source_and_phi_merge` 检查 `thread_id()` 标成 Divergent，并将不同常量作为 phi 输入。在 divergent control 下结果必须 Divergent，在 uniform control 下输出是 uniform 但未知常量。
- `live_value_peak_counts_set_bits` 给两组活跃集合，检查峰值为最大 set-bit 数。
- static check 确认 uniformity source API 返回 `ValueState`。这些测试没有覆盖 CFG、post-dominator、嵌套分支或真实 GPU occupancy。

## 结果反馈与完成判据

题面实现的是显式输入 control 状态的 uniformity helper，没有嵌套 CFG/IPDOM 分析。现有测试通过后，不要把它解释为完整 GPU 控制依赖分析已完成。

- `divergent_thread_source_and_phi_merge` 失败时分别检查源值 uniformity、phi 输入值和 `control_is_divergent` 参数。发散控制下不同常量汇合应为 Divergent。
- `live_value_peak_counts_set_bits` 失败时逐个数每个活跃集合的 set bits，再取最大值。
- `.static_checks` 失败时检查 `thread_id()` 返回类型是否仍为 `ValueState`。
- 若测试通过但你无法解释嵌套分支，画出 post-dominator 关系。该扩展当前未由测试实现或验证。

完成时现有 runtime/static 检查通过，并能区分 Uniformity 与编译期常量、活跃值峰值与真实 occupancy。现有裁判不证明 IPDOM、控制依赖或真实 GPU 资源占用分析。

## 面试自测

1. 解释 uniform 与 divergent 是“同一 warp/wavefront lane 间值是否相同”的属性，不等同于值是否编译期常量。
2. 说明为什么发散条件下两个不同常量汇合，phi 结果仍可能 divergent；若两路常量相同又如何判断。
3. 画一个 if/else 的 post-dominator 关系，说明 immediate post-dominator 和控制依赖的关联，并指出嵌套分支需要怎样传播控制状态。
4. 解释 M4 的 `phi` helper 接收 `control_is_divergent` 是抽象接口，不代表当前实现已分析 CFG 控制依赖。
5. 说明 SSA live-value peak 只粗略近似寄存器压力。真实 occupancy 还取决于寄存器分配粒度、硬件资源、wave/block 配置等因素。
