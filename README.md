# C++20 编译器面试训练仓库

这个仓库用逐题实现、编译期约束、运行测试和 Sanitizer 反馈训练系统/GPU 编译器岗位常见的 C++ 能力。请把每题 README 当作该题的任务书，把本页当作通用操作手册。

## 第一次启动

以下命令在 WSL/Linux 的 Bash 终端运行。不要在 PowerShell 提示符里直接运行 Bash 脚本。

```bash
cd ~/cpp_practice
cmake --preset dev
./scripts/katas.sh list
./scripts/katas.sh run s1_01_const_and_init
```

`dev` 是练习模式，构建 `stage*/` 里的题面实现。第一次运行某题时，部分检查可能失败，这是定位练习点的反馈。题目也可能有检查已经通过，甚至题面本身已覆盖当前裁判。不要为了制造红色结果而改测试。

如果脚本提示 `Permission denied`，先用 Bash 解释器启动同一脚本，这不会改动仓库文件。

```bash
bash scripts/katas.sh run s1_01_const_and_init
```

## 每题照着做

1. 用 `./scripts/katas.sh list` 找到题目，再读该题 README 的目标、支持范围、裁判说明和自测题。
2. 看 `exercise.hpp` / `exercise.cpp`，确认公开接口和 TODO。随后读 `tests.cpp`、`static_checks.cpp` 与 `compile_fail/`，了解裁判覆盖的行为。不要修改这些裁判文件来让结果变绿。
3. 先运行一次该题，记录失败的 CTest 名称、第一条断言或 Sanitizer 报告，以及你对根因的假设。
4. 每次只修一个相关问题，保持公开 API 不变，除非题目 README 明确要求扩展。改完立刻重跑同一题。
5. 按下方反馈表判断下一步。若是运行失败，优先修正第一处根因，再重跑，不要被后续连锁报告带偏。
6. 单题所有检查通过后，脱离代码完成该题 README 的口述自测。不会解释测试为何通过时，先补推演和边界分析。
7. 用 `./scripts/katas.sh next` 找下一个未通过的题。它会从列表开头重跑已通过题目，并停在第一个失败题，不会保存独立进度状态。

单题完整反馈的推荐命令是：

```bash
./scripts/katas.sh run s1_01_const_and_init
```

`run` 会先构建该题的运行测试程序，再由 CTest 执行该题注册的 runtime、static 和 compile-fail 检查。请给出无歧义的完整题号片段。

需要手动拆开构建和运行时，可用：

```bash
cmake --build build/dev --target s1_01_const_and_init_tests -j
ctest --test-dir build/dev -R 's1_01_const_and_init' --output-on-failure
```

直接调用 CTest 前要确保运行测试程序已构建。否则“找不到可执行文件”属于构建步骤未完成，不是题目断言失败。

## 反馈代表什么

| 反馈 | 含义 | 下一步 |
|---|---|---|
| CMake configure 失败 | preset、工具链、CMakeLists 或实现文件路径尚未配置成功 | 先读最上方第一条 CMake 错误。检查当前目录、题目文件是否存在和 GCC/Clang 是否可用，再运行 `cmake --preset dev`。 |
| 编译失败或出现 `-Werror` | 题面实现还未形成可供裁判运行的程序，警告也会使构建失败 | 从编译器指出的第一个源文件和行号开始修复。先处理类型、声明、模板实例化或生命周期问题，再重跑单题。 |
| `*.tests` 失败且显示 `KATA_CHECK` | 运行期观察值与裁判期望不符 | 用该题 README 对应的测试名称定位行为，再查看相应 `exercise.*` 分支。先检查第一个失败条件和实际值。 |
| `Tracked` 计数断言失败 | 构造/复制/移动/析构次数或存活对象数与操作路径不符 | 先看测试在操作前是否 reset 计数，再逐步列出新对象、旧对象和作用域退出时各自应走的特殊成员函数。 |
| ASan/UBSan 报告 | 已执行路径触发内存错误或未定义行为，例如越界、释放后使用、重复释放或有符号溢出 | 从第一段报告读取错误类别和调用栈，定位首个属于练习实现的栈帧。修复根因并再次运行，不要屏蔽 Sanitizer。 |
| `*.static_checks` 失败 | 编译期约束翻译单元未能成功编译 | 查看编译器输出中的 `static_assert`、concept 或类型表达式。回到公开类型和函数签名检查 const、explicit、copy/move、noexcept 或布局。这个检查不会执行程序。 |
| `*.compile_fail.<name>.control` 失败 | 负向测试的 control 版本没能编译，probe 的结果无法作为有效证据 | 查看该 control 的第一个编译错误。先确认题目接口本身可用、probe 所需 include 存在，再观察 probe。 |
| `*.compile_fail.<name>` 通过 | probe 按设计编译失败，CTest 将预期失败计为通过 | 这说明该特定非法表达式被拒绝。它不表示 probe 应该能编译，也不单独证明整个接口都正确。 |
| `*.compile_fail.<name>` 失败 | probe 意外编译成功，目标接口约束没有生效 | 对照该 probe 的表达式检查 explicit、删除的特殊成员、const 限制或类型边界。control 应先成功，确保错误不是别处引起。 |
| `Not Run` / 依赖未满足 | 某项前置检查未通过，CTest 跳过依赖项 | 先修复同一 compile-fail 组的 control，再重新跑该题。 |
| `100% tests passed` | 本次 CTest 选择的所有检查均通过 | 确认命令包含目标题的全部测试。它只证明当前裁判和输入范围通过，不证明没有未测试的 UB、所有 ABI 或所有输入都正确。 |

CTest 的测试名包含题目名和检查类别。`runtime` 运行断言测试，`static` 编译静态检查目标，`compile_fail` 验证编译成功/失败约束。可以只看一个类别：

```bash
ctest --test-dir build/dev -L runtime --output-on-failure
ctest --test-dir build/dev -L static --output-on-failure
ctest --test-dir build/dev -L compile_fail --output-on-failure
```

这些命令运行的是构建目录中已配置的测试。第一次使用时先执行 `cmake --preset dev` 和 `cmake --build --preset dev -j`。

## 练习模式与参考解模式

- `dev` 构建题面实现，供你练习。用 `./scripts/katas.sh run <题号>` 迭代。
- `solutions` 构建 `solutions/` 下的参考实现，裁判保持不变。它用于核对仓库裁判和参考实现，不代表你写的题面代码已通过。

两个 preset 使用独立的 `build/dev` 与 `build/solutions` 目录。切换模式时不要复用同一构建目录。

```bash
cmake --preset solutions
cmake --build --preset solutions -j
ctest --test-dir build/solutions --output-on-failure
```

先独立完成推理和修复，再查看参考解。查看后关掉参考解，重新回到 `dev` 检查自己的实现。

## 完成一题的标准

- 单题 CTest 全部通过，编译没有警告，Sanitizer 没有报告。
- 题面公开接口保持题目要求，测试和 compile-fail probe 未被改写来绕开裁判。
- 能口述至少一个正常输入和一个边界输入的对象状态或算法步骤。
- 能解释该题复杂度、所有权/生命周期/UB 边界，并指出裁判覆盖和未覆盖内容。

通过 sanitizer 只说明本次执行路径未触发已检测类别的问题。它不证明程序不存在未定义行为。对 `string_view`、`span`、迭代器和裸指针，仍需说明 owner 活多久、引用在哪些操作后失效。

## 题面代码不一定都是 TODO

看到 TODO 时按其要求修复，不要删除约束。没有 TODO 时，先读 README 和测试，判断当前工作是审查、验证、补测试还是完成明确标出的扩展。题面可能已通过现有裁判，但仍留下文档明确列出的边界或进阶任务。Stage 4 M3/M4 的现有用例可通过，也不表示已实现完整 worklist、CFG 控制依赖或真实 GPU occupancy 分析。

建议只改 `exercise.hpp` / `exercise.cpp` 中的练习实现。`tests.cpp`、`static_checks.cpp`、`compile_fail/`、根 CMake 和 `common/` 是裁判或基础设施。若你认为测试有误，先记录证据，不要通过放宽测试来消除失败。

## 口述自测与复练

每题建议用 4–6 分钟，Stage 3/4 图算法最多 8 分钟。按下面顺序讲，不看参考解：

1. **建模**，先说清对象、所有者、基本块或数据结构之间的关系。
2. **推演**，用一个具体输入逐步追踪对象状态、引用有效性、集合变化或控制流。
3. **复杂度和边界**，给出时间/空间复杂度。说明异常、空输入、越界或生命周期边界中至少一个相关场景。
4. **引用证据**，指出具体测试、静态断言、计数器或 Sanitizer 如何支持结论，并说出一项它没有验证的事情。

每项记 0 或 1 分，总分 0–4。模型、推演、边界与复杂度、测试证据各一分。3–4 分表示本轮完成。0–2 分时写下卡住的具体一步，合上代码重新讲一次，然后重跑相关测试。隔天再用不同输入复讲，避免只记住实现。

### 可选的 AI 调试练习

1. 先独立读第一条失败输出，写下根因假设和一条能验证它的最小输入。
2. 再请 AI 提出修复建议。将建议拆成具体代码变化，检查它是否保留对象不变量、异常安全和题目接口约束。
3. 亲自应用建议，运行单题裁判并比较改动前后输出。若建议只让一个断言变绿，却破坏其他约束，撤销或修正它。
4. 口述证据链，包括观察到的报告、假设、修改、测试结果和未验证的范围。AI 的解释本身不是通过证据。

正式面试、在线测评或招聘方评估题应由本人独立完成，除非招聘方规则明确允许 AI。

## 全仓验收

完成题面后重新配置、构建并运行所有检查：

```bash
cmake --preset dev
cmake --build --preset dev -j
ctest --test-dir build/dev --output-on-failure
```

如果只完成两周核心线，可以先检查 Stage 1–3 和 Stage 4 M1–M2，再把 M3/M4 作为扩展。按阶段筛选时先确认当前 build 已配置：

```bash
ctest --test-dir build/dev -L stage1 --output-on-failure
ctest --test-dir build/dev -L stage2 --output-on-failure
ctest --test-dir build/dev -L stage3 --output-on-failure
ctest --test-dir build/dev -R 'm1_ir_cfg|m2_local_optimization' --output-on-failure
```

全仓通过表示本仓库现有的固定检查通过。它不替代陌生题代码阅读、白板推演或其他 LLVM 项目经验。

## 课程路线

| 阶段 | 内容 |
|---|---|
| Stage 1 | const/初始化、布局、视图生命周期、RAII/Rule of Five、多态 |
| Stage 2 | UniquePtr、shared/weak 所有权、小型 Vector、移动/RVO/转发、失效引用/UB、DSA 与代码审查 |
| Stage 3 | Arena、BitSet、虚分发与 variant、整数 ID 图 |
| Stage 4 M1–M2 | 三地址 IR、CFG、不可达块、DOT、DCE/LVN、参考解释器差分 |
| Stage 4 M3–M4 | 活跃性、支配关系、uniformity 与活跃值峰值，作为进阶扩展 |

## 14 天建议

每天至少 4 小时。可以安排 2.5–3 小时实现与验证、约 1 小时口述自测，剩余时间复盘失败输出或补做边界练习。

| 天 | 练习重点 |
|---|---|
| 1–5 | Stage 1，每天一题 |
| 6 | `unique_ptr` 与 `shared_ptr`/`weak_ptr` 所有权 |
| 7 | 原始存储、小型 Vector 与 `noexcept` 移动 |
| 8 | 移动/RVO、const `std::move`、引用折叠与完美转发 |
| 9 | 迭代器失效、别名与整数 UB |
| 10 | DSA 分组排序、栈边界和代码审查 |
| 11 | Arena 与 BitSet |
| 12 | tagged/variant 分发与整数 ID 图 |
| 13 | Stage 4 M1，IR、CFG、不可达块和 DOT |
| 14 | M2，DCE/LVN、参考解释器差分和限时口述模拟 |

如果核心题意外耗时，先确保每题完成反馈闭环，再把 M3/M4 留作扩展。所有练习统一以 C++20 为准。旧书写法的替代方式只在相关题目页说明，条款号只用于已核验的教材内容。

## 教学边界

Stage 4 的输入是有限三地址教学语法，不是 LLVM IR。M1/M2 不实现完整 parser、SSA verifier 或普遍正确性证明。M4 的 SSA 活跃值只是物理寄存器压力的粗略代理，不能直接等同于真实硬件 Occupancy。GPU occupancy 还受目标硬件资源、分配粒度、线程束/线程块配置和后端规则影响。
