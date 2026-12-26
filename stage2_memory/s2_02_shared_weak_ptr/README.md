# s2_02 · shared_ptr 与 weak_ptr

**目标**：区分共享所有权边和观察关系，修复节点互相持有造成的引用环。

`Tracked` 析构计数和 `weak_ptr::expired()` 检查对象是否在图离开作用域后销毁。LeakSanitizer 提供额外泄漏裁判。

**旧书写法 → C++20**。共享/弱所有权使用 `std::shared_ptr` 与 `std::weak_ptr`。`auto_ptr` 不用于共享语义，所有权应由明确的 RAII 类型表达。

**面试追问**：引用计数何时归零？为什么弱引用不延长对象生命？这个图中哪条边应该拥有对象？

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s2_02_shared_weak_ptr\.' --output-on-failure
```

- `non_owning_back_edge_does_not_keep_a_cycle_alive` 建立互相可观察的两个节点，检查双方连接可见，离开 owning scope 后两个 `weak_ptr` 都 expired，`TrackedFor<Tag>::alive()` 为 0。
- static checks 编译实例化 Node 模板，并检查观察接口在 const Node 上可用。LeakSanitizer 是补充证据，析构计数是显式裁判。
- 题面用 shared/shared 边会让引用计数无法归零。修复时通常保留一条强拥有边，将反向观察边改成 weak。不能只检查 `use_count()`，要检查对象真正销毁。

## 结果反馈与完成判据

题面初跑时，离开 owning scope 后对象仍存活，生命周期断言可能失败，LeakSanitizer 也可能报告泄漏。先看明确的 `Tracked`/`expired()` 断言，再用泄漏报告补充定位。

- `non_owning_back_edge_does_not_keep_a_cycle_alive` 失败时画出两条边的所有权方向，检查反向观察字段是否仍然是强引用。
- `.static_checks` 失败时查看模板实例化和 const observer 接口，不要把它当作循环引用检测。
- LSan 报告说明进程结束时存在未释放分配，需结合 `Tracked` 析构计数追踪对象为何仍被拥有。

完成时 scope 退出后两个 observer 都 expired、Tracked 存活计数为零，且相关测试无泄漏报告。引用计数数值本身不能替代对象析构证据。

## 面试自测

1. 画出对象、控制块、shared owner 和 weak observer 的关系，分别标出强/弱计数的作用。
2. 对本题节点图指出 owner 边与 observer 边，解释两条 shared 边为什么构成环，以及 weak 边如何打破环。
3. 说明 `weak_ptr::lock()` 的并发语义和返回值检查方式。为什么先 `expired()` 再访问不是可靠的两步操作？
4. 解释 shared_ptr 控制块线程安全不代表被管理对象本身线程安全。
5. 面试自测时区分“引用计数归零”“析构发生”“资源释放”的时间关系，并说明计数探针和 LSan 各自能看到什么。
