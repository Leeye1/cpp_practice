# s2_04 · 移动、RVO 与转发

修复不必要的 `std::move`、const 对象移动退化为复制、引用捕获超出被引用对象生命周期等问题；用受约束转发引用保留值类别。

裁判检查结果和 `decltype` 引用类型。面试时能解释 NRVO、const 右值、引用折叠和转发引用的条件。

**旧书写法 → C++20**：以 `std::unique_ptr`/值语义管理资源；万能引用写法补充 concepts/requires 约束。避免把 `std::move` 当作移动本身。

**追问**：命名右值引用表达式是什么值类别？为什么 `return std::move(local)` 可能妨碍 NRVO？

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s2_04_move_and_rvo_traps\.' --output-on-failure
```

- `box_return_and_forwarding_preserve_value_category` 检查返回对象内容，并用 `Box&` 调用验证 `get_text` 返回 `std::string&`，而不是复制出字符串。
- `const_move_and_capture_lifetime_are_checked` 检查 const 对象上的 `std::move` 实际退化为复制，并对临时 owner 的引用捕获执行读取。题面应被 ASan 报 heap-use-after-free，修复版由值捕获保留独立值。
- static checks 用 concept 约束确认 `Box` 满足转发接口，并以 `decltype` 检查左值调用保留引用类型。
- 直接写 `return std::move(local)` 在 GCC `-Werror` 下会产生 pessimizing-move 警告。本题用转发辅助函数隐藏该警告，以便观察 NRVO 语义；参考解直接返回局部变量。

## 面试自测

1. 对 `T&&`、`const T&&`、`T&` 说明 `std::move` 只做 cast，最终能否移动由重载决议决定。
2. 写出 `T&&` 在模板推导中的两种替换，推导 `T=U&` 时引用折叠如何得到 `U&`。
3. 解释完美转发的约束条件，指出为什么普通右值引用参数不自动成为 forwarding reference。
4. 比较 `return local;`、`return std::move(local);` 和返回成员/条件表达式时的 copy elision 机会。
5. 解释引用捕获绑定到谁、被捕获对象何时销毁，以及 ASan 为什么能在当前测试中定位错误。
