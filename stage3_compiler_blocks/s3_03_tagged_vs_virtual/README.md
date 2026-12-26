# s3_03 · 虚分发与 tagged variant

同一组常量/加法节点使用虚函数和 `std::variant`+`std::visit` 分发。比较节点尺寸时需说明虚方案的对象、指针与分配开销，不把单个 `sizeof` 当总体性能结论。

追问：LLVM 为何偏好显式类型 ID 与 `isa`/`dyn_cast` 风格？RTTI、虚表和 variant 分别适合什么边界？

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s3_03_tagged_vs_virtual\.' --output-on-failure
```

- `both_dispatch_models_compute_same_small_operation` 对 virtual `VAdd` 和 variant `Add` 输入相同操作数，检查两种分发结果相同，并确认 variant 存储尺寸非零。
- static check 确认基类为多态类型。该检查没有直接测分发延迟，单次 `sizeof` 也不等价于整体内存成本。
- 自行扩展时可统计节点数组、指针/堆分配和访问次数，再用相同操作序列比较，避免用不公平的单节点数据推断性能。

## 结果反馈与完成判据

题面已实现两种分发方式，没有待修复 TODO。现有测试全绿时，按同一输入检查两种表示的语义，再讨论测试没有测量的性能因素。

- `both_dispatch_models_compute_same_small_operation` 失败时分别跟踪 virtual `VAdd` 和 variant `Add` 的操作数与分发入口。
- `.static_checks` 失败时检查 virtual 基类声明，确认测试中的继承路径仍是多态类型。
- 如果只观察到 `sizeof` 值，不要据此宣布某种设计更快。需要比较完整节点存储、分配次数和等价访问负载。

完成时 runtime/static 检查通过，并能说明结果等价不等于性能等价。当前测试不覆盖分发延迟或真实工作负载性能。

## 面试自测

1. 画出 virtual 节点的对象、vptr、vtable 和派生数据布局，说明调用点通常需要哪些信息。
2. 解释 variant 尺寸通常受最大 alternative 和 discriminator 影响，`visit` 如何按 tag 分发。
3. 比较开放扩展的继承接口与封闭类型集合的 variant，分别讨论 ABI、可扩展性、缓存局部性和编译期穷尽性。
4. 说明 LLVM 风格 `isa`/`dyn_cast` 怎样依赖显式 classof/type ID，为什么可避免通用 RTTI 依赖。
5. 口述测量设计，包括等价工作负载、优化级别、重复次数和如何避免只看 `sizeof` 下结论。
