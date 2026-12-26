#pragma once
// =============================================================================
// common/tracked.hpp
//
//   第 1 部分  kata::test —— 零依赖极简测试框架
//              KATA_TEST / KATA_CHECK / KATA_CHECK_EQ / KATA_REQUIRE / KATA_MAIN
//   第 2 部分  kata::BasicTracked / kata::Tracked —— 生命周期计数探针
//              精确统计 默认构造 / 值构造 / 拷贝构造 / 移动构造 / 拷贝赋值 / 移动赋值 / 析构，
//              并在"重复析构""对未构造的原始内存赋值"时立即终止进程。
//
// 用法（tests.cpp）：
//     #include "tracked.hpp"
//     KATA_TEST(vector_growth_never_copies) {
//         kata::Tracked::reset();
//         ...
//         KATA_CHECK_EQ(kata::Tracked::counters().copies(), 0);
//     }
//     KATA_MAIN();
//
// 运行单个/部分测试：./build/.../s1_01_const_and_init_tests <子串>...   列出：--list
// =============================================================================

#include <compare>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <ranges>
#include <source_location>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

// =============================================================================
// 第 1 部分：测试框架
// =============================================================================
namespace kata::test {

struct TestCase {
    const char* name;
    void (*fn)();
    const char* file;
    int line;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> cases;
    return cases;
}

inline int& failure_count() {
    static int n = 0;
    return n;
}

// KATA_REQUIRE 失败时抛出，用于中止当前测试用例（不会中止整个进程）。
struct RequireFailure {};

struct Registrar {
    Registrar(const char* name, void (*fn)(), const char* file, int line) {
        registry().push_back(TestCase{name, fn, file, line});
    }
};

// 输出格式 "file:line: error: ..."，IDE / 终端里可直接点击跳转。
inline void report(const char* file, int line, std::string_view what, std::string_view detail = {}) {
    ++failure_count();
    std::cout << file << ':' << line << ": error: " << what << '\n';
    if (!detail.empty()) {
        std::cout << "    " << detail << '\n';
    }
    std::cout.flush();
}

template <class T>
concept Streamable = requires(std::ostream& os, const T& v) { os << v; };

template <class T>
std::string to_display(const T& v) {
    if constexpr (std::same_as<T, bool>) {
        return v ? "true" : "false";
    } else if constexpr (std::same_as<T, char> || std::same_as<T, signed char> ||
                         std::same_as<T, unsigned char>) {
        return std::to_string(static_cast<int>(v));
    } else if constexpr (std::same_as<T, std::nullptr_t>) {
        return "nullptr";
    } else if constexpr (std::is_pointer_v<T> && std::is_object_v<std::remove_pointer_t<T>>) {
        std::ostringstream os;
        os << static_cast<const volatile void*>(v);
        return os.str();
    } else if constexpr (Streamable<T>) {
        std::ostringstream os;
        os << v;
        return os.str();
    } else if constexpr (std::ranges::input_range<const T>) {
        std::string out = "[";
        bool first = true;
        for (const auto& e : v) {
            if (!first) out += ", ";
            first = false;
            out += to_display(e);
        }
        return out + "]";
    } else {
        return "<不可打印>";
    }
}

// std::cmp_equal 只接受"标准整数类型"（不含 bool 与字符类型）。
template <class T>
concept CmpInteger = std::integral<T> && !std::same_as<T, bool> && !std::same_as<T, char> &&
                     !std::same_as<T, wchar_t> && !std::same_as<T, char8_t> &&
                     !std::same_as<T, char16_t> && !std::same_as<T, char32_t>;

template <class A, class B>
bool equal(const A& a, const B& b) {
    if constexpr (CmpInteger<A> && CmpInteger<B>) {
        return std::cmp_equal(a, b);  // 有符号/无符号混合比较也安全，不触发 -Wsign-compare
    } else {
        return a == b;
    }
}

template <class A, class B>
bool check_eq(const A& actual, const B& expected, const char* actual_expr, const char* expected_expr,
              const char* file, int line) {
    if (equal(actual, expected)) {
        return true;
    }
    report(file, line,
           std::string("KATA_CHECK_EQ(") + actual_expr + ", " + expected_expr + ")",
           "实际值: " + to_display(actual) + "    期望值: " + to_display(expected));
    return false;
}

inline bool matches_filters(std::string_view name, const std::vector<std::string_view>& filters) {
    if (filters.empty()) return true;
    for (std::string_view f : filters) {
        if (name.find(f) != std::string_view::npos) return true;
    }
    return false;
}

inline int run_all(int argc, char** argv) {
    std::vector<std::string_view> filters;
    for (int i = 1; i < argc; ++i) filters.emplace_back(argv[i]);

    if (!filters.empty() && filters.front() == "--list") {
        for (const TestCase& tc : registry()) std::cout << tc.name << '\n';
        return 0;
    }

    int ran = 0;
    int failed = 0;
    for (const TestCase& tc : registry()) {
        if (!matches_filters(tc.name, filters)) continue;
        ++ran;
        failure_count() = 0;
        // 先 flush：如果 ASan/UBSan 在用例中途终止进程，你仍能看到是哪个用例。
        std::cout << "[ RUN      ] " << tc.name << std::endl;
        try {
            tc.fn();
        } catch (const RequireFailure&) {
            // 已经在 report() 中打印过
        } catch (const std::exception& e) {
            report(tc.file, tc.line, "测试用例抛出了未捕获的异常", e.what());
        } catch (...) {
            report(tc.file, tc.line, "测试用例抛出了未捕获的非 std::exception 异常");
        }
        if (failure_count() == 0) {
            std::cout << "[       OK ] " << tc.name << std::endl;
        } else {
            ++failed;
            std::cout << "[  FAILED  ] " << tc.name << " (" << failure_count() << " 处断言失败)"
                      << std::endl;
        }
    }

    if (ran == 0) {
        std::cout << "没有匹配的测试用例。\n";
        return 1;
    }
    std::cout << "==== " << (ran - failed) << '/' << ran << " 个用例通过 ====" << std::endl;
    return failed == 0 ? 0 : 1;
}

}  // namespace kata::test

#define KATA_TEST(name)                                                                          \
    static void kata_test_fn_##name();                                                           \
    static const ::kata::test::Registrar kata_test_reg_##name{#name, &kata_test_fn_##name,       \
                                                               __FILE__, __LINE__};              \
    static void kata_test_fn_##name()

// 条件按"上下文转换为 bool"求值，因此对 explicit operator bool 的类型同样可用。
#define KATA_CHECK(cond)                                                                         \
    do {                                                                                         \
        if (!(cond)) ::kata::test::report(__FILE__, __LINE__, "KATA_CHECK(" #cond ")");          \
    } while (false)

#define KATA_CHECK_EQ(actual, expected)                                                          \
    static_cast<void>(                                                                           \
        ::kata::test::check_eq((actual), (expected), #actual, #expected, __FILE__, __LINE__))

// REQUIRE 系列：失败时中止当前用例（后续断言依赖这一条成立时使用）。
#define KATA_REQUIRE(cond)                                                                       \
    do {                                                                                         \
        if (!(cond)) {                                                                           \
            ::kata::test::report(__FILE__, __LINE__, "KATA_REQUIRE(" #cond ")");                 \
            throw ::kata::test::RequireFailure{};                                                \
        }                                                                                        \
    } while (false)

#define KATA_REQUIRE_EQ(actual, expected)                                                        \
    do {                                                                                         \
        if (!::kata::test::check_eq((actual), (expected), #actual, #expected, __FILE__,          \
                                    __LINE__))                                                   \
            throw ::kata::test::RequireFailure{};                                                \
    } while (false)

// 在每个 tests.cpp 末尾写一次：KATA_MAIN();
// 同时内置 Sanitizer 默认选项，直接运行测试程序（不经过 ctest）也能得到同样严格的检查。
#define KATA_MAIN()                                                                              \
    extern "C" const char* __asan_default_options() {                                            \
        return "detect_leaks=1:detect_stack_use_after_return=1:check_initialization_order=1:"    \
               "strict_init_order=1:strict_string_checks=1:print_summary=1";                     \
    }                                                                                            \
    extern "C" const char* __ubsan_default_options() { return "print_stacktrace=1"; }            \
    int main(int argc, char** argv) { return ::kata::test::run_all(argc, argv); }                \
    static_assert(true, "KATA_MAIN() 后面需要分号")

// =============================================================================
// 第 2 部分：生命周期计数探针
// =============================================================================
namespace kata {

struct LifetimeCounters {
    long default_ctor = 0;
    long value_ctor = 0;
    long copy_ctor = 0;
    long move_ctor = 0;
    long copy_assign = 0;
    long move_assign = 0;
    long dtor = 0;

    [[nodiscard]] constexpr long constructed() const noexcept {
        return default_ctor + value_ctor + copy_ctor + move_ctor;
    }
    [[nodiscard]] constexpr long alive() const noexcept { return constructed() - dtor; }
    [[nodiscard]] constexpr long copies() const noexcept { return copy_ctor + copy_assign; }
    [[nodiscard]] constexpr long moves() const noexcept { return move_ctor + move_assign; }

    friend bool operator==(const LifetimeCounters&, const LifetimeCounters&) = default;

    friend std::ostream& operator<<(std::ostream& os, const LifetimeCounters& c) {
        return os << "{default=" << c.default_ctor << " value=" << c.value_ctor
                  << " copy_ctor=" << c.copy_ctor << " move_ctor=" << c.move_ctor
                  << " copy_assign=" << c.copy_assign << " move_assign=" << c.move_assign
                  << " dtor=" << c.dtor << " alive=" << c.alive() << '}';
    }
};

enum class MoveNoexcept : bool { No = false, Yes = true };

// Tag：不同测试用不同 Tag 即可拥有互不干扰的计数器。
// NE ：移动操作是否标 noexcept（Stage 2 用它验证 vector 扩容时 move_if_noexcept 的行为）。
template <class Tag = void, MoveNoexcept NE = MoveNoexcept::Yes>
class BasicTracked {
public:
    static constexpr bool kNoexceptMove = (NE == MoveNoexcept::Yes);
    static constexpr int kMovedFromValue = -1;

    [[nodiscard]] static LifetimeCounters& counters() noexcept {
        static LifetimeCounters c{};
        return c;
    }
    static void reset() noexcept {
        counters() = LifetimeCounters{};
        copy_budget() = -1;
    }
    // 故障注入：之后再允许 n 次拷贝，第 n+1 次拷贝抛 std::runtime_error；n < 0 表示不限。
    static void throw_after_copies(long n) noexcept { copy_budget() = n; }

    BasicTracked() noexcept { ++counters().default_ctor; }
    explicit BasicTracked(int v) noexcept : value_{v} { ++counters().value_ctor; }

    BasicTracked(const BasicTracked& other) : value_{other.value_} {
        other.check_usable("拷贝构造的源对象");
        consume_copy_budget();
        ++counters().copy_ctor;
    }

    BasicTracked(BasicTracked&& other) noexcept(kNoexceptMove) : value_{other.value_} {
        other.check_usable("移动构造的源对象");
        other.value_ = kMovedFromValue;
        other.state_ = State::MovedFrom;
        ++counters().move_ctor;
    }

    BasicTracked& operator=(const BasicTracked& other) {
        check_usable("拷贝赋值的目标对象");
        other.check_usable("拷贝赋值的源对象");
        consume_copy_budget();
        value_ = other.value_;
        state_ = State::Alive;
        ++counters().copy_assign;
        return *this;
    }

    BasicTracked& operator=(BasicTracked&& other) noexcept(kNoexceptMove) {
        check_usable("移动赋值的目标对象");
        other.check_usable("移动赋值的源对象");
        if (this != &other) {
            value_ = other.value_;
            other.value_ = kMovedFromValue;
            other.state_ = State::MovedFrom;
        }
        state_ = State::Alive;
        ++counters().move_assign;
        return *this;
    }

    ~BasicTracked() {
        check_usable("析构");
        ++counters().dtor;
        // volatile 写：防止编译器把"对象生命期结束前的最后一次写入"当作死存储删掉，
        // 这样第二次析构时才能读到 Destroyed 标记。
        *static_cast<volatile State*>(&state_) = State::Destroyed;
    }

    [[nodiscard]] int value() const noexcept {
        check_usable("读取 value()");
        return value_;
    }
    [[nodiscard]] bool is_moved_from() const noexcept { return state_ == State::MovedFrom; }

    friend bool operator==(const BasicTracked& a, const BasicTracked& b) noexcept {
        return a.value() == b.value();
    }
    friend std::strong_ordering operator<=>(const BasicTracked& a, const BasicTracked& b) noexcept {
        return a.value() <=> b.value();
    }
    friend std::ostream& operator<<(std::ostream& os, const BasicTracked& t) {
        return os << "Tracked(" << t.value_ << (t.is_moved_from() ? ", moved-from)" : ")");
    }

private:
    // 固定底层类型：任意位模式都是合法枚举值，UBSan 不会在读取"垃圾状态"时先报错。
    enum class State : std::uint32_t {
        Alive = 0x7A11'CE00u,
        MovedFrom = 0x7A11'CE01u,
        Destroyed = 0xDEAD'BEEFu,
    };

    static long& copy_budget() noexcept {
        static long budget = -1;
        return budget;
    }
    static void consume_copy_budget() {
        long& b = copy_budget();
        if (b == 0) throw std::runtime_error("kata::Tracked: 注入的拷贝失败");
        if (b > 0) --b;
    }

    void check_usable(const char* what) const noexcept {
        if (state_ == State::Alive || state_ == State::MovedFrom) return;
        std::cerr << "\n[kata::Tracked] 致命错误: " << what << " —— 该对象"
                  << (state_ == State::Destroyed ? "已经被析构过（重复析构 / 析构后使用）"
                                                 : "从未被构造（把原始内存当对象用了？）")
                  << std::endl;
        std::abort();
    }

    int value_ = 0;
    State state_ = State::Alive;
};

using Tracked = BasicTracked<>;
template <class Tag>
using TrackedFor = BasicTracked<Tag>;
template <class Tag = void>
using TrackedMayThrowMove = BasicTracked<Tag, MoveNoexcept::No>;

// RAII 守卫：构造时清零计数器，离开作用域时断言没有泄漏（alive() == 0）。
template <class T = Tracked>
class [[nodiscard]] LifetimeScope {
public:
    explicit LifetimeScope(std::source_location loc = std::source_location::current())
        : loc_{loc} {
        T::reset();
    }
    LifetimeScope(const LifetimeScope&) = delete;
    LifetimeScope& operator=(const LifetimeScope&) = delete;
    ~LifetimeScope() {
        if (T::counters().alive() != 0) {
            test::report(loc_.file_name(), static_cast<int>(loc_.line()),
                         "LifetimeScope: 作用域结束时仍有对象存活（泄漏或漏析构）",
                         test::to_display(T::counters()));
        }
    }

private:
    std::source_location loc_;
};

}  // namespace kata
