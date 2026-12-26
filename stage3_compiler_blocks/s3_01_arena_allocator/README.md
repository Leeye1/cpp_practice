# s3_01 · Arena 分配器

实现按字节分配并满足任意合法二次幂对齐的 bump arena。存储由块级 RAII 管理，reset 批量释放。

**裁判**：对齐断言与 sanitizer。对象析构策略需在设计说明中交代，当前 Arena 仅管理原始字节，调用方负责非平凡对象析构。

面试追问：对齐计算为何需要向上取整？单次分配何时退化为新块分配？编译器 IR arena 与普通堆分配的取舍是什么？

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s3_01_arena_allocator\.' --output-on-failure
```

- `arena_honors_requested_alignment_and_returns_distinct_addresses` 检查分配结果非空、16-byte 地址对齐，且后续分配使用不同地址。它没有观察内部 block 数量，因此不证明 block reuse。
- static check 确认 Arena 不可复制，防止两个对象误认为自己拥有同一批块。
- Sanitizer 覆盖块生命周期/释放。当前测试没有穷尽超大对齐、整数溢出、块耗尽和非平凡对象析构策略，完成后可加边界测试。

## 结果反馈与完成判据

题面已有可用实现且没有 TODO。首次 CTest 可能全绿。此时任务是验证对齐路径并解释未覆盖边界，不要为了得到失败而改实现。

- `arena_honors_requested_alignment_and_returns_distinct_addresses` 失败时检查 cursor 对齐公式、剩余空间判断和新 block 的 base 地址。
- `.static_checks` 失败时检查 Arena 是否意外变成可复制类型，避免两个 arena 共享同一 backing storage 的所有权。
- Sanitizer 报告时从调用栈追踪分配与 reset/析构的释放配对。

完成时现有测试通过，并能解释 1-byte 和 16-byte 对齐、分配扩容与非平凡对象析构责任。通过现有裁判不代表超大对齐和整数溢出已覆盖。

## 面试自测

1. 画出 block base、used cursor、padding 和返回地址，推导向上对齐公式。说明要求 alignment 为 2 的幂时按位 mask 的依据。
2. 说明一次 bump 分配何时 O(1)，何时需要申请新 block，并给出总分配字节量的复杂度表达。
3. Arena reset 释放 backing blocks 时，已构造对象的析构函数会不会自动运行？如何设计 destructor registry 或限制对象类型？
4. 比较 Arena、`std::pmr::monotonic_buffer_resource` 和普通 `new` 的生命周期与线程安全责任。
5. 解释整数加法溢出会怎样破坏对齐边界检查，并给出先验证 size/alignment 再计算的办法。
