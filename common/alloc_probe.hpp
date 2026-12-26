#pragma once
// =============================================================================
// common/alloc_probe.hpp —— 全局堆分配计数探针（用于验证"零拷贝 / 零分配"）
//
// ⚠️ 只能在一个程序的【恰好一个】翻译单元里 #include（通常是 tests.cpp）：
//    它替换了全局 operator new / delete（替换函数不能是 inline 的）。
//    如果被两个 .cpp 包含，链接阶段会报 multiple definition —— 这是故意的。
//
// 用法：
//     kata::AllocProbe probe;
//     do_work();
//     const long n = probe.allocations();   // 这段代码执行期间 operator new 被调用的次数
//
// 与 ASan 共存：这里的 operator new/delete 转调 malloc/free，ASan 依然拦截 malloc/free，
// 所以 use-after-free / overflow / leak 检测照常工作。
// =============================================================================

#include <atomic>
#include <cstddef>
#include <cstdlib>
#include <new>

namespace kata {

inline std::atomic<long> g_operator_new_calls{0};

class AllocProbe {
public:
    AllocProbe() noexcept : start_{g_operator_new_calls.load()} {}
    [[nodiscard]] long allocations() const noexcept { return g_operator_new_calls.load() - start_; }

private:
    long start_;
};

namespace detail {
inline void* counted_malloc(std::size_t n) noexcept {
    g_operator_new_calls.fetch_add(1);
    return std::malloc(n == 0 ? 1 : n);
}
}  // namespace detail

}  // namespace kata

void* operator new(std::size_t n) {
    if (void* p = kata::detail::counted_malloc(n)) return p;
    throw std::bad_alloc{};
}
void* operator new[](std::size_t n) {
    if (void* p = kata::detail::counted_malloc(n)) return p;
    throw std::bad_alloc{};
}
void* operator new(std::size_t n, const std::nothrow_t&) noexcept {
    return kata::detail::counted_malloc(n);
}
void* operator new[](std::size_t n, const std::nothrow_t&) noexcept {
    return kata::detail::counted_malloc(n);
}
void operator delete(void* p) noexcept { std::free(p); }
void operator delete[](void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
void operator delete[](void* p, std::size_t) noexcept { std::free(p); }
void operator delete(void* p, const std::nothrow_t&) noexcept { std::free(p); }
void operator delete[](void* p, const std::nothrow_t&) noexcept { std::free(p); }
