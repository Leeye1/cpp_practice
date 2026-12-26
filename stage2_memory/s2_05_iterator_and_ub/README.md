# s2_05 · 失效引用与未定义行为

审查容器修改后迭代器失效和有符号整数溢出。运行时裁判验证扩容后的内容与溢出异常路径。

**旧书原则 → C++20**：指针运算必须遵循对象生命周期和边界；用 `std::span` 表达连续范围时仍需保证底层存储稳定。Sanitizer 只能发现部分 UB，不能替代推理。

**追问**：哪些 vector 操作会使引用失效？为什么未定义行为可能使优化结果看起来违反直觉？

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s2_05_iterator_and_ub\.' --output-on-failure
```

- `append_does_not_use_invalidated_iterator` 先保存首元素地址，再触发 vector 扩容并读取。题面应让 ASan 报 heap-use-after-free，修复版按扩容后的有效容器读取。
- `checked_sum_rejects_overflow` 要求 signed int 加法在发生 UB 前检测边界并抛 `overflow_error`。
- static check 锁定查询函数的返回类型。UBSan/ASan 只能覆盖执行到的路径，不能证明所有别名规则或整数输入都安全。

## 结果反馈与完成判据

第一次运行时，扩容后的旧指针读取可能触发 ASan。溢出检查和静态返回类型检查可能已经通过，因此要按 CTest 名称逐项判断，不能只看总状态。

- `append_does_not_use_invalidated_iterator` 报 use-after-free 时，检查扩容前保存的地址如何被再次读取。修复后应从仍然有效的容器状态取值。
- `checked_sum_rejects_overflow` 失败时，检查边界条件是否在执行 `a + b` 前判断，并分别考虑正数和负数 `b`。
- `.static_checks` 失败时检查 `load_word` 声明是否保持题目要求的返回类型。

完成时 runtime 和 static 检查全部通过、没有 Sanitizer 报告，并能解释扩容失效规则及溢出边界推导。未触发的指针别名场景仍需通过语言规则推理。

## 面试自测

1. 按标准失效规则列出 vector 插入、reserve、erase、resize 后引用/迭代器的有效性条件。
2. 解释为什么保存 `&v[0]` 不是 owner，也不会跟随 vector realloc 更新。
3. 给出安全修复方式并说明每种方式的成本，例如先计算索引、增长后重新取地址或预留容量。指出 reserve 不能保证未来无限次插入都不失效。
4. 解释 signed overflow 是 UB，而 unsigned 运算按模数回绕；说明 `-O2` 优化器如何基于 UB 假设简化代码。
5. 对溢出检查写出 `max - b`/`min - b` 边界推导，考虑正负 b，不先执行可能溢出的加法。
