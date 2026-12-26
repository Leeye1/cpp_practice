# s1_05 · 切片与虚函数

**一句话目标**：在多态接口中保留动态类型，并确保通过基类接口销毁对象时完整释放派生资源。

## 练习范围

修复按值传递造成的对象切片，并补齐多态基类的析构契约。题目还记录基类构造和析构期间虚调用的实际分发结果，提醒这些阶段不会调用尚未构造或已经销毁的派生部分。

## 裁判

运行测试检查动态分发、切片和构造/析构阶段行为。编译期断言要求基类具有虚析构函数。题面派生类持有堆资源，若经缺少虚析构的基类指针删除，派生清理不会执行，可能导致资源泄漏和未定义行为；Sanitizer/泄漏检查可用于观察实现差异。

## 旧书条款 → 现代 C++20 替代写法

已核验的《Effective Modern C++》Item 12 对应 `override`，Item 41 的相关讨论涉及按值传递与切片风险。《A Tour of C++》中已核验的虚析构、`override` 概念用于本题。多态基类使用 `virtual ~Base() = default`；接口参数用引用或指针保留动态类型，现代 C++20 用 `override` 让编译器核对重写关系。构造/析构期间的虚函数调用不应依赖派生行为。

## 面试关注点

能解释基类值传递为什么切片、虚析构如何影响动态销毁，以及构造/析构阶段虚分发的边界。资源成员通常由 RAII 类型持有，不应依赖调用方记得逐层释放。

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s1_05_slicing_and_virtual\.' --output-on-failure
```

- `dispatch_preserves_the_dynamic_instruction_type` 经基类接口调用 opcode，确认动态类型实现被调度。
- `construction_and_destruction_do_not_dispatch_to_derived_overrides` 记录基类构造/析构阶段看到的 dispatch 值，并与完整构造后的虚调用结果对照。
- `polymorphic_deletion_releases_derived_members` 用活动资源计数确认派生资源分配后，经基类 owner 删除时正确释放。
- static check 强制基类有 virtual destructor。Sanitizer/LeakSanitizer 可能报告缺失虚析构导致的类型不匹配或资源泄漏。该问题属于题目故意保留的 UB，运行期结果依编译器而异。

## 结果反馈与完成判据

初次运行可能在静态检查中直接指出基类缺少虚析构，也可能先看到动态分发或资源计数不符。删除多态对象时的 UB 表现与 Sanitizer 报告会因工具链而异，不要以“某次没报错”判定安全。

- `dispatch_preserves_the_dynamic_instruction_type` 失败时检查接口是否按基类引用/指针调用，以及派生函数是否正确 `override`。
- `construction_and_destruction_do_not_dispatch_to_derived_overrides` 失败时先核对题面记录值，再按构造/析构阶段的动态类型规则推演。
- `polymorphic_deletion_releases_derived_members` 失败时检查基类销毁契约和派生资源的 RAII 路径。
- `.static_checks` 失败时查看 `std::has_virtual_destructor_v` 断言所指的基类。

完成时所有静态和 runtime 检查通过，派生资源活动计数回到零，并且没有 Sanitizer 报告。动态类型检查不证明所有多态接口都适合经基类指针删除。

## 面试自测

1. 给出按 `Base` 值传递 `Derived` 时对象切片的状态图，再说明引用和指针参数如何保留动态类型。
2. 解释为什么有虚函数的可多态销毁基类通常需要 `virtual ~Base() = default`，以及 protected non-virtual destructor 适用的接口设计。
3. 写出构造、完整对象期、析构三个阶段虚调用可能分派到的实现，并解释派生部分为何在前后阶段不可用。
4. 区分“派生析构没运行”这个直接后果与 sanitizer 是否一定报告，避免把 UB 的某次表现当成标准保证。
5. 面试自测要在 3 分钟内讲清切片、动态分发、销毁契约以及本题每一种裁判的职责。
