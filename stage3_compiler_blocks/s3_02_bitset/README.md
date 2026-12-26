# s3_02 · BitSet

用 `vector<uint64_t>` 表示任意长度位集合，实现置位、清位、计数、并/交/差与比较。越界和尺寸不匹配明确抛出异常。

裁判跨越 64 位 word 边界验证操作。它将被 Stage 4 活跃变量分析复用。

追问：worklist 数据流为何适合 BitSet？逐位表示与 word 并行操作的复杂度分别如何？

## 怎么检验

```bash
ctest --test-dir build/dev -R '^s3_02_bitset\.' --output-on-failure
```

- `bitset_sets_counts_and_differences` 在 bit 0、64、129 置位，跨越 word 边界检查 count，再做集合差并验证被清除与保留的位。
- static check 确认 BitSet 可复制，便于数据流迭代保存旧状态并比较是否收敛。
- 当前 runtime 没逐项测试并集、交集、尺寸不匹配和范围错误。可以添加 0/63/64/127/128 边界、全零集合和不同 bit-count 操作。

## 结果反馈与完成判据

题面已有主要 BitSet 操作实现且没有 TODO。若初次 CTest 全绿，按当前检查范围完成解释与边界审查，不要为了制造失败破坏实现。

- `bitset_sets_counts_and_differences` 失败时先算出 bit 0、64、129 的 word/offset，再检查差集后的目标 bit。
- `.static_checks` 失败时检查 BitSet 是否仍可复制，数据流算法需要复制旧状态并比较收敛。
- 若扩展测试失败，先区分逻辑 bit 数和底层 `uint64_t` word 宽度，再检查边界和尺寸不匹配约定。

完成时现有裁判通过，并能解释跨 word 操作的结果和复杂度。现有裁判只覆盖置位、计数和差集的少量边界，不证明并集/交集或所有非法输入都正确。

## 面试自测

1. 手算 bit `i` 对应的 word `i/64` 和偏移 `i%64`，解释 `uint64_t{1} << offset` 为什么避免有符号移位问题。
2. 分析 N 位集合的存储空间与一次并集/交集的时间复杂度，和逐 bit bool 数组比较。
3. `count()` 如何处理最后一个 word 中超出逻辑 bit 数的高位？如果所有写入都受边界检查，是否仍需 mask？
4. 说明数据流分析中如何用 `old != next` 检测固定点，以及 worklist 如何减少不必要扫描。
5. 举例说明 bitset 复用在 live-in/live-out 集合时，ID 到 bit index 的映射必须稳定。
