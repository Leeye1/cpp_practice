# C++20 编译器面试训练仓库

面向系统/GPU 编译器实习面试，训练 C++ 对象模型、所有权、连续容器、轻量算法与代码审查，并用微型 IR 项目衔接编译器工作。它不能替代 LLVM 项目经验或完整面试准备。

## 构建与裁判

环境为 Linux/WSL2、GCC 或 Clang、CMake ≥ 3.20、CTest。编译统一启用 C++20、`-Wall -Wextra -Wpedantic -Werror -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined`。

```bash
cmake --preset dev
cmake --build --preset dev -j
ctest --test-dir build/dev -R 's1_01' --output-on-failure

cmake --preset solutions
cmake --build --preset solutions -j
ctest --test-dir build/solutions --output-on-failure
ctest --test-dir build/solutions -L runtime --output-on-failure
ctest --test-dir build/solutions -L static --output-on-failure
ctest --test-dir build/solutions -L compile_fail --output-on-failure
```

`dev` 使用题面实现，部分测试应失败。`solutions` 用 `solutions/` 同名实现配同一裁判。compile-fail 检查使用隔离的 `EXCLUDE_FROM_ALL` probe，CTest 先验证 control 可编译，再将 probe 的编译失败视作通过。不要用题面失败作为参考解验证结果。

Rustlings 风格命令支持 `./scripts/katas.sh list`、`next`、`run <filter>`。脚本在 Linux/WSL shell 执行。

## 课程路线

| 阶段 | 内容 | 主要裁判 |
|---|---|---|
| Stage 1 | const/初始化、布局、视图生命周期、RAII/Rule of Five、多态 | 静态断言、compile-fail、Tracked、Sanitizer |
| Stage 2 | UniquePtr、shared/weak 所有权、小型 Vector、移动/RVO/转发、失效引用/UB、DSA 与代码审查 | 类型约束、计数探针、边界与 sanitizer |
| Stage 3 | Arena、BitSet、虚分发与 variant、整数 ID 图 | 对齐、跨 word 位操作、拓扑排序与环检测 |
| Stage 4 M1–M2 | 三地址 IR、CFG、不可达块、DOT、局部优化和参考解释器差分 | 固定程序优化前后输出逐项比较 |
| Stage 4 M3–M4 | 活跃性、支配树、控制依赖、divergence 和活跃值峰值 | 进阶扩展，不阻塞两周主线 |

## 14 天建议

每天至少 4 小时，可安排 2.5–3 小时编码/验证、约 1 小时口述追问，其余复盘错题。

| 天 | 重点 |
|---|---|
| 1–5 | Stage 1 每天一题 |
| 6 | UniquePtr 与 shared/weak 所有权 |
| 7 | 原始存储、小型 Vector、`noexcept` 移动 |
| 8 | 移动/RVO、const `std::move`、引用折叠和完美转发 |
| 9 | 迭代器失效、别名与整数 UB |
| 10 | 分组排序、栈边界、复杂度和代码审查 |
| 11 | Arena 与 BitSet |
| 12 | variant/tag 分发与整数 ID 图 |
| 13 | M1：IR、CFG、不可达块与 DOT |
| 14 | M2：DCE/LVN、语义比对与限时口述模拟 |

## 面试练习方式

每题完成后，脱离代码用几分钟解释对象状态变化、复杂度、错误根因、裁判覆盖范围及其编译器场景。Stage 2 DSA 题需说明时间/空间复杂度。另选一个失败用例做 AI 辅助调试口述，亲自复现建议、检查标准/代码依据，再运行测试确认，不能把模型输出当作验证。

### 口述自测评分

每题限时 4–6 分钟，按以下四项各自打 0 或 1 分。

1. **模型**：能先说明对象/数据结构/控制流关系，再进入术语。
2. **推演**：能手算一个具体输入或对象状态变化，并说出关键不变量。
3. **代价与边界**：能给复杂度、生命周期/异常/UB 边界，至少指出一个未覆盖场景。
4. **验证**：能指出本题哪条断言或工具支持结论，以及该测试不能证明什么。

3–4 分算本轮完成。0–2 分时标记卡点，隔天重讲一次，不先打开参考解背答案。Stage 3/4 算法题可放宽到 8 分钟，但需画图并逐轮列出至少一次状态更新。

### AI 调试口述流程

选择一个你尚未修复的失败用例，先自己读 sanitizer/断言输出并提出根因假设，再让 AI 给建议。口述时依次说明原始证据、建议改动、建议是否符合 C++ 对象/控制流规则、如何最小化复现、改动前后测试结果。最终以本地编译和测试为准。不要在正式面试、在线测评或招聘方评估中调用 AI，除非规则明确允许。

正式面试、在线测评或招聘方评估题应由本人独立完成。此仓库练习以自编题和公开概念为主。

## 当前教学边界

M1/M2 IR 是受限教学语法，不是 LLVM IR。当前 parser 不支持 phi，也不实现完整 SSA 校验；若扩展 phi，必须明确每个前驱边对应的 incoming 值。参考解释器用于固定小程序差分，不证明一般程序等价。Stage 4 M3/M4 目前作为后续扩展目标。

SSA 级活跃值只是物理寄存器压力的粗糙代理，不能直接等同于真实硬件 Occupancy。GPU occupancy 还取决于目标硬件资源、分配粒度、线程束/线程块配置和编译器后端规则。

## 教材版本

所有练习以 C++20 为准。旧书中的 `auto_ptr`、旧式 typedef、动态异常规范和手写资源管理示例需分别按 `unique_ptr`、`using`、无异常规范及 RAII/Rule of Zero/Five 更新。只有确认书本正文后才引用条款号；题目 README 中的章节和 Item 号只用于已核验内容。
