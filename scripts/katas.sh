#!/usr/bin/env bash
# =============================================================================
# scripts/katas.sh —— Rustlings 风格的进度驱动
#
#   ./scripts/katas.sh            # = next：按顺序构建+测试每道题，停在第一道未通过的题
#   ./scripts/katas.sh run s1_03  # 只构建+测试名字里含 s1_03 的题，打印完整输出
#   ./scripts/katas.sh list       # 列出全部已发布的题
#
# 环境变量：
#   BUILD_DIR   构建目录（默认 <repo>/build/dev；建议放到 MEGA/网盘同步目录之外，如 ~/katas-build/dev）
#   JOBS        并行编译数（默认 nproc）
#   KATAS_USE_SOLUTIONS=ON  首次配置时使用参考解（自检用）
# =============================================================================
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${BUILD_DIR:-$ROOT/build/dev}"
JOBS="${JOBS:-$(nproc 2>/dev/null || echo 4)}"

ensure_configured() {
  if [[ ! -f "$BUILD_DIR/CMakeCache.txt" ]]; then
    cmake -S "$ROOT" -B "$BUILD_DIR" -DKATAS_USE_SOLUTIONS="${KATAS_USE_SOLUTIONS:-OFF}" || exit 1
  fi
}

kata_dirs() {
  local d
  for d in "$ROOT"/stage*/s*_*/ "$ROOT"/stage4_capstone_ir/m*_*/; do
    [[ -f "$d/CMakeLists.txt" ]] && echo "${d%/}"
  done
}

# 构建并测试一道题；返回 0 表示全部裁判通过
run_kata() {
  local dir="$1" kata
  kata="$(basename "$dir")"
  echo "==================== $kata ===================="
  if ! cmake --build "$BUILD_DIR" --target "${kata}_tests" -j "$JOBS"; then
    echo "✗ $kata：运行期测试程序编译失败（先让题面代码重新编译通过）"
    return 1
  fi
  # 编译期裁判（static_checks / compile_fail）由 ctest 调用 cmake --build 完成
  ctest --test-dir "$BUILD_DIR" -R "^${kata}\\." --output-on-failure
}

cmd="${1:-next}"
case "$cmd" in
  list)
    kata_dirs | while read -r d; do echo "${d#"$ROOT"/}"; done
    ;;
  run)
    filter="${2:?用法: katas.sh run <题号片段，如 s1_03>}"
    ensure_configured
    found=0
    while read -r d; do
      if [[ "$(basename "$d")" == *"$filter"* ]]; then
        found=1
        run_kata "$d" || exit 1
      fi
    done < <(kata_dirs)
    [[ $found == 1 ]] || { echo "没有名字包含 '$filter' 的题"; exit 2; }
    ;;
  next)
    ensure_configured
    while read -r d; do
      kata="$(basename "$d")"
      log="$(mktemp)"
      if run_kata "$d" >"$log" 2>&1; then
        echo "  ✔ $kata"
        rm -f "$log"
      else
        cat "$log"
        rm -f "$log"
        echo
        echo "▶ 当前关卡: $kata"
        echo "  题面:     ${d#"$ROOT"/}/README.md"
        echo "  单独重跑: ./scripts/katas.sh run $kata"
        exit 1
      fi
    done < <(kata_dirs)
    echo "🎉 所有已发布的关卡都通过了！"
    ;;
  *)
    echo "用法: $0 [next|run <filter>|list]"
    exit 2
    ;;
esac
