# s1_02 · 布局、对齐与 padding

**一句话目标**：根据目标 ABI 推导字段偏移，并通过字段重排减少布局浪费而不破坏对齐约束。

## 练习范围

依次处理手算布局、IR 指令头字段重排、空 allocator 成员、cache-line 对齐计数器和 GPU kernel 参数 ABI。不要使用 packed 属性绕过对齐。

## 裁判

`static_assert` 检查 `sizeof`、`alignof`、字段 offset、标准布局和 trivially-copyable。运行期测试再从数组地址与实际字节序列校验 cache-line 间距和 kernel 参数偏移。

## 旧书条款 → 现代 C++20 替代写法

本题按 C++20 对象布局和标准类型特征判断，不使用编译器私有 packed 布局。可将旧式 `typedef` 写法升级为 `using`，并用 `[[no_unique_address]]` 表达无状态成员可不占独立存储的意图。教材没有在题面中引用未经核验的具体章节或 Item 编号。

## 面试关注点

能够手算成员对齐和尾部 padding，解释字段重排的收益与 ABI 兼容风险，并区分标准布局、平凡可复制和“可以随意 memcpy”之间的关系。

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s1_02_layout_and_padding\.' --output-on-failure
```

- `static_checks.cpp` 在当前 64-bit ABI 假设下检查原布局的 offset、优化后 `InstrHeader` 的 24-byte 大小、8-byte 对齐、standard-layout/trivially-copyable 属性、空 allocator 和 `[[no_unique_address]]` 相关对象尺寸，以及 `KernelArgs` 的 ABI offset。
- `c_lane_counters_never_share_a_cache_line` 检查数组元素地址按 cache-line 对齐且彼此间距至少一条 cache line。
- `d_kernel_args_bytes_match_device_abi` 按指定 offset 读取字段，检查真实字节序列能与 ABI 约定相符。
- 这些断言与测试绑定目标平台布局。换成 32-bit target 或不同 ABI 时，先确认该题假设，不要把平台差异误判成语言规则。

## 结果反馈与完成判据

题面中的布局 TODO 可能让 `static_checks` 在编译期失败，也可能让运行期布局断言失败。两者都应先按第一条失败定位，不要把 ABI 不同导致的断言与字段重排错误混为一谈。

- `static_checks.cpp` 报错时先看断言所列的 size、alignment 或 offset，再根据成员类型和声明顺序手算 padding。
- `c_lane_counters_never_share_a_cache_line` 失败时检查成员对齐和数组 stride。只对单个对象地址做对齐不能保证数组元素间距满足要求。
- `d_kernel_args_bytes_match_device_abi` 失败时逐个核对 `KernelArgs` 字段 offset、类型宽度和实际填充，不要直接改读取偏移来迎合结果。

完成时静态与运行期检查都通过，并能手算目标 ABI 下的布局。测试能验证指定平台的尺寸和字节位置，不能证明其他 ABI 具有相同布局，也不能证明 cache-line 设计确实提升了性能。

## 面试自测

1. 现场按成员声明顺序手算 `sizeof` 和每个 `offsetof`，把每次 padding 的原因说出来，再说明重排为什么能省空间。
2. 解释 `alignof(T)`、`sizeof(T)`、尾部 padding 和数组步长之间的关系。
3. 说明 `[[no_unique_address]]` 是布局许可而非字段可随意消失的承诺，并讲清它对 ABI 的影响。
4. 区分标准布局、平凡可复制和 trivially destructible。回答为什么“trivially copyable”不代表跨进程/跨 ABI 的任意字节序列都安全。
5. 解释 false sharing 与对象布局的联系，并说明本题 cache-line 测试只能验证地址间距，不能证明实际性能提升。
