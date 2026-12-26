# s1_04 · RAII 与 Rule of Five

**一句话目标**：使拥有资源的对象在复制、移动、自赋值和异常路径下都保持单一且明确的所有权。

## 练习范围

`TrackedOwner` 用指针拥有一个生命周期计数对象。修复浅拷贝、重复释放、资源替换和移动后源对象状态。这里显式管理指针是为了训练自定义资源所有者，普通业务类型优先使用 Rule of Zero。

## 裁判

`Tracked` 统计构造、复制、移动和析构次数。运行期测试验证深拷贝、旧资源释放、移动所有权转移和自赋值，ASan 检查重复释放及 use-after-free。编译期检查复制能力与 `noexcept` 移动接口。

## 旧书条款 → 现代 C++20 替代写法

已核验的《Effective Modern C++》Item 14 与 Item 17 对应 `noexcept` 和特殊成员函数设计。《A Tour of C++》§5.3–5.6 涉及资源管理与 Rule of Zero。旧式 Rule of Three 思路在需要自定义资源所有权时扩展为完整复制/移动语义；`auto_ptr` 的独占所有权用途应改用 `std::unique_ptr`。旧式动态异常规范（例如 `throw()`）在现代 C++ 中已移除，用 `noexcept` 表达不抛异常的承诺。裸 `new`/`delete` 仅保留在本题自定义 owner 的教学实现中，常规业务类型优先使用 Rule of Zero 和标准 RAII 类型。

## 面试关注点

解释复制构造、复制赋值、移动构造和移动赋值的差异，说明 copy-and-swap 的异常安全性，以及为何自移动赋值也应有定义良好的行为。

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s1_04_raii_and_rule_of_five\.' --output-on-failure
```

- `copy_is_deep_and_lifetimes_are_balanced` 检查复制后地址不同、值独立、copy ctor 次数为 1，并确认作用域退出时 `Tracked::alive()==0`。
- `copy_assignment_handles_self_assignment_and_releases_old_value` 检查自赋值不丢值、普通复制赋值保留独立存储、旧目标资源被释放，作用域中/结束时存活数正确。
- `move_transfers_ownership_and_move_self_assignment_is_safe` 检查源 owner 变空、目标接管原地址，并检查自移动不释放资源或重复计为 move assignment。
- static checks 确认复制接口存在，移动构造和移动赋值承诺 `noexcept`。ASan 检查重复释放和已释放对象使用，Tracked 检查漏析构。

## 结果反馈与完成判据

题面初次运行可能由浅拷贝引出重复释放或生命周期计数失败。若 ASan 先中止进程，先修复首个报告，再重新运行以观察后续断言。

- `copy_is_deep_and_lifetimes_are_balanced` 失败时看复制构造是否另建资源、复制值，以及作用域结束时是否恰好销毁所有对象。
- `copy_assignment_handles_self_assignment_and_releases_old_value` 失败时检查自赋值保护、分配失败时目标状态，以及替换旧资源的顺序。
- `move_transfers_ownership_and_move_self_assignment_is_safe` 失败时检查源指针清空、目标旧资源释放和自移动后的类不变量。
- `.static_checks` 失败时对照复制/移动特殊成员的可用性与 `noexcept` 声明。Tracked 计数失败不等于 sanitizer 报错，二者分别检查生命周期数量和非法内存行为。

完成时所有 runtime/static 检查通过、Tracked 的存活计数归零且无 Sanitizer 报告。测试验证指定操作序列，不覆盖所有分配失败注入时机。

## 面试自测

1. 逐行追踪一次深拷贝和一次移动，写出每个对象的指针状态、值和析构责任。
2. 解释 Rule of Zero、Three、Five 各自适用边界。成员已经是 `unique_ptr` 或 `vector` 时，为什么通常不手写整套特殊成员？
3. 说明 copy-and-swap 如何提供异常安全，代价可能是什么。若拷贝分配失败，目标对象应保持什么状态？
4. 给出移动后对象的类不变量，并说明自移动赋值用地址判断、swap 或先清空分别有什么行为。
5. `noexcept` 对标准容器扩容策略有什么影响？测试里的计数器怎样支持你的结论，哪些情形没有被它覆盖？
