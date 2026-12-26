# s2_04 · 移动、RVO 与完美转发陷阱

**目标**：区分返回值优化、显式移动、const 下的 `std::move` 和转发引用的值类别，并修复悬垂引用捕获。

本题没有 TODO 标记。按检查项审查 `exercise.cpp` 和 `exercise.hpp` 中的实现，保留公开 API。重点确认 `make_box()` 返回局部对象的方式、`get_text()` 的值类别传递，以及 lambda 捕获对象的 owner 生命周期。

**C++20 写法**：返回具名局部对象时让编译器执行 NRVO，避免为了“移动”而返回指向局部对象的引用。完美转发使用 `T&&` 推导、引用折叠和 `std::forward<T>`。`std::move` 只是转换为右值表达式，const 对象通常仍不能绑定非 const 移动构造函数。

## 旧书概念 → 现代 C++20 替代写法

本题不引用未经核验的教材条款号。需要转发时使用 `std::forward<T>` 保留值类别，返回具名局部对象时保留 NRVO 机会，lambda 若需延长捕获数据生命期则按值捕获或捕获具有足够长生命期的 owner。

## 裁判

- `box_return_and_forwarding_preserve_value_category` 检查 Box 返回值仍可读，以及 lvalue 参数经 `get_text` 后仍得到 `std::string&`。
- `const_move_and_capture_lifetime_are_checked` 检查 const 对象移动表达式实际落到复制路径，并调用 lambda 读取捕获值。
- `static_checks.cpp` 用 concept 和 `decltype` 锁定转发接口对 lvalue 的返回类型。
- ASan/UBSan 检查从已销毁对象读取的行为。未出现报告不能证明引用生命周期正确，仍需追踪捕获对象的 owner。

## 怎么检验

```bash
./scripts/katas.sh run s2_04_move_and_rvo_traps
```

## 结果反馈与完成判据

题面没有 TODO，初次运行可能在返回值或 lambda 捕获路径触发 Sanitizer，也可能某些值断言暂时通过。对悬垂读取，某次返回了期望数字并不代表代码有效。

- `box_return_and_forwarding_preserve_value_category` 失败时先检查 `make_box()` 是否返回了局部对象的引用，再检查 `get_text()` 有没有丢掉原始值类别。
- `const_move_and_capture_lifetime_are_checked` 若 sanitizer 报 heap-use-after-free，检查 init-capture 中临时 `unique_ptr` 的销毁时点和被引用对象的生命周期。
- `.static_checks` 失败时对照 `HasText` 和 `decltype(get_text(...))`，确认 lvalue 转发后仍是引用。
- 若所有测试通过，仍须检查 `exercise.cpp` 中被测表达式的生命周期。Sanitizer 只能对本次执行路径提供证据。

完成时 runtime/static 检查通过且无 Sanitizer 报告。能说明返回局部对象如何触发 NRVO、const `std::move` 为什么可能复制，以及引用捕获由谁保证存活。

## 面试自测

1. 对 `T&&` 模板参数分别传入 lvalue 和 rvalue，推导 `T`，再用引用折叠解释参数和返回类型。
2. 解释 `return local;`、`return std::move(local);` 和 `return ref_to_local;` 的差别。
3. 说明 const 对象上的 `std::move` 产生什么类型的表达式，为什么移动构造函数通常无法接收它。
4. 画出 lambda 捕获对象与临时 owner 的生命周期，指出如何改为安全的值捕获。
5. 解释本题计数断言与 Sanitizer 分别能证明什么，以及哪项结论仍须依赖语言规则推理。
