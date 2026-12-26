# s2_01 · 独占所有权

**目标**：实现只可移动的极简 owner，正确处理移动赋值与移动自赋值。

运行测试检查所有权转移和资源替换。编译期断言与独立 compile-fail probe 检查复制接口不可用。ASan 检查重复释放。

**旧书写法 → C++20**。`auto_ptr` 的独占所有权用途使用 `std::unique_ptr`。裸指针只用于本题显式练习自定义 owner 的规则。

**面试追问**：移动后源对象应处于什么状态？移动赋值为什么要先释放已有资源？Rule of Zero 何时可以取代手写特殊成员？

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s2_01_unique_ptr\.' --output-on-failure
```

- `ownership_move_clears_source_and_preserves_value` 检查 move construction 后源 owner 为空、目标仍指向原资源且值不变。
- `move_assignment_releases_previous_owner_and_handles_self_move` 检查赋值目标原资源被释放、源资源转移，以及 `p = std::move(p)` 不丢失资源。
- static checks 验证类型不可复制、移动构造/赋值为 noexcept。compile-fail probe 单独尝试复制构造，control/probe 机制确保错误来自被禁止的复制表达式。
- ASan 捕获两个 owner 同时析构同一指针造成的 double free。这里裸 `new` 只用于说明自定义 owner 的责任。

## 结果反馈与完成判据

题面初跑可能出现所有权转移、自移动或静态不可复制检查失败。compile-fail 的 control 应通过，probe 编译失败并被 CTest 判为通过。

- `ownership_move_clears_source_and_preserves_value` 失败时检查 move constructor 是否接管指针并把源置空。
- `move_assignment_releases_previous_owner_and_handles_self_move` 失败时检查目标旧资源是否释放、源资源是否唯一转移，以及自移动路径是否保留有效状态。
- `.static_checks` 失败时检查拷贝成员是否被删除、move 成员是否可用且满足 `noexcept`。
- compile-fail control 失败时先修 probe 所用接口或 include。control 通过但 probe CTest 失败时，复制表达式仍能编译。

完成时 runtime/static/compile-fail 全通过，无 double free 或泄漏报告，且移动后的源对象仍可安全析构。测试不覆盖空指针解引用的防护，因为本题接口没有承诺该检查。

## 面试自测

1. 画出 `source -> p` 移动到 `destination` 前后的指针所有权图，并说明移动后源对象必须仍可析构。
2. 移动赋值若不先释放 destination 原指针，会造成什么问题？若先 delete 再处理可能抛异常的资源，异常安全有何风险？
3. 说明为何本题禁止复制，为什么标准 `unique_ptr` 默认删除器可以是空状态，以及带状态 deleter 对尺寸/移动的影响。
4. 逐项说明 `get`、`operator*`、`operator->`、显式 bool 的前置条件。本题是否对空指针解引用做保护？
5. 自测完成标准是能解释“唯一 owner”不等于“裸指针不可出现”，而是所有权责任必须唯一且可追踪。
