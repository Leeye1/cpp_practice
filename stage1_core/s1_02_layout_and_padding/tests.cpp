// 运行期裁判：布局的主裁判在 static_checks.cpp；这里从"真实字节"和"真实地址"角度再验证一次。
#include "exercise.hpp"
#include "tracked.hpp"

#include <array>
#include <cstdint>
#include <cstring>
#include <span>
#include <vector>

using namespace kata::s1_02;

namespace {

// 按设备端的视角，从字节流中固定偏移处读出一个标量。
template <class T>
T load_at(std::span<const unsigned char> bytes, std::size_t offset) {
    T value{};
    if (offset + sizeof(T) <= bytes.size()) std::memcpy(&value, bytes.data() + offset, sizeof(T));
    return value;
}

}  // namespace

KATA_TEST(c_lane_counters_never_share_a_cache_line) {
    std::vector<LaneCounter> lanes(8);  // C++17 起 vector 会使用对齐版 operator new
    for (std::size_t i = 0; i < lanes.size(); ++i) {
        const auto addr = reinterpret_cast<std::uintptr_t>(&lanes[i]);
        KATA_CHECK_EQ(addr % kCacheLineBytes, 0u);
        if (i > 0) {
            const auto prev = reinterpret_cast<std::uintptr_t>(&lanes[i - 1]);
            KATA_CHECK(addr - prev >= kCacheLineBytes);
        }
    }
}

KATA_TEST(d_kernel_args_bytes_match_device_abi) {
    const KernelArgs args =
        make_kernel_args(0x0000'7F00'1000'0000ull, 0x0000'7F00'2000'0000ull, 1024u, 0.5f, 42u);

    std::array<unsigned char, sizeof(KernelArgs)> bytes{};
    std::memcpy(bytes.data(), static_cast<const void*>(&args), sizeof(KernelArgs));
    const std::span<const unsigned char> view{bytes};

    KATA_CHECK_EQ(sizeof(KernelArgs), 32u);
    KATA_CHECK_EQ(load_at<std::uint64_t>(view, 0), 0x0000'7F00'1000'0000ull);
    KATA_CHECK_EQ(load_at<std::uint64_t>(view, 8), 0x0000'7F00'2000'0000ull);
    KATA_CHECK_EQ(load_at<std::uint32_t>(view, 16), 1024u);
    KATA_CHECK_EQ(load_at<float>(view, 20), 0.5f);
    KATA_CHECK_EQ(load_at<std::uint32_t>(view, 24), 42u);
    KATA_CHECK_EQ(load_at<std::uint32_t>(view, 28), 0u);
}

KATA_MAIN();
