# s2_03 · 原始存储与 noexcept 移动

实现最小连续容器，分别管理已分配存储与已构造对象。扩容时使用 `std::move_if_noexcept`，保证异常移动类型可走拷贝回退。

裁判使用 `Tracked` 统计复制/移动与析构，并静态验证容器不可复制且可 noexcept 移动。要求说明异常安全边界和容量增长复杂度。

**旧书原则 → C++20**：Rule of Three 升级为 Rule of Zero/Five；原始内存使用 `std::construct_at`、`std::destroy_at` 与对齐分配接口，生产代码优先标准容器。

**面试追问**：为什么 `vector` 关心移动构造的 `noexcept`？对象何时开始生命周期？单次 push 与摊销复杂度分别是什么？

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s2_03_vector_noexcept_move\.' --output-on-failure
```

- `noexcept_move_growth_moves_existing_elements` 先建立一个元素，再触发容量增长。计数断言区分新元素的拷贝与旧元素的移动，确认扩容没有复制旧元素。
- `potentially_throwing_move_uses_copy_fallback` 对 `noexcept(false)` 的 Tracked 类型触发扩容，检查新元素构造加旧元素搬迁的拷贝次数，并要求移动构造次数为 0。
- static checks 检查容器不可复制且可 noexcept 移动。Sanitizer 覆盖对象生命周期和释放路径。
- 测试采用 `emplace_back(const T&)` 教学接口，未覆盖 allocator 自定义、完整迭代器接口、扩容溢出和所有异常注入组合。完成后可自行加异常构造失败用例。

## 结果反馈与完成判据

题面没有 TODO 标记，但当前扩容实现仍需按测试检查。常见初始反馈是 `noexcept_move_growth_moves_existing_elements` 通过而 `potentially_throwing_move_uses_copy_fallback` 失败，因为扩容无条件移动了旧元素。

- `noexcept_move_growth_moves_existing_elements` 失败时逐项拆分新元素构造和旧元素搬迁的计数，检查扩容是否对旧元素选择移动。
- `potentially_throwing_move_uses_copy_fallback` 失败时检查 `grow()` 是否按 `std::move_if_noexcept` 的语义选择拷贝回退。
- `.static_checks` 失败时核对容器的 copy/move 特殊成员和移动异常保证。
- Sanitizer 报告时先检查新旧存储中已构造对象的数量、异常清理和释放对齐参数。

完成时两种类型的计数都符合预期，static 检查通过且无 Sanitizer 报告。计数证明本测试路径的构造选择，不代表所有异常注入时刻都具备强异常保证。

## 面试自测

1. 逐步讲解 raw storage、对象构造、已构造元素计数和析构顺序。为什么对刚分配的内存直接赋值是错误的？
2. 解释 `std::move_if_noexcept` 的选择条件，指出“move constructor 可能抛异常”为什么会改变扩容策略。
3. 对 N 次 append 分析摊销复杂度，并说明单次扩容仍可能是 O(n)。
4. 若第 k 次复制构造抛异常，说明新缓冲区哪些对象要销毁，原容器状态何时可保持不变。
5. 用实际计数值解释 copy ctor 和 move ctor 的含义，避免把测试中插入新元素的复制误认为扩容搬迁复制。
