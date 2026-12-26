#pragma once
// s1_04 · RAII 与 Rule of Five
// TODO：修复浅拷贝造成的别名、重复释放和自赋值问题。保持公开 API 不变。

#include "tracked.hpp"

namespace kata::s1_04 {

class TrackedOwner {
public:
    explicit TrackedOwner(int value);
    TrackedOwner(const TrackedOwner& other);
    TrackedOwner& operator=(const TrackedOwner& other);
    TrackedOwner(TrackedOwner&& other) noexcept;
    TrackedOwner& operator=(TrackedOwner&& other) noexcept;
    ~TrackedOwner();

    [[nodiscard]] bool has_value() const noexcept;
    [[nodiscard]] int value() const noexcept;
    void set(int value);
    [[nodiscard]] const void* storage_address() const noexcept;

private:
    kata::Tracked* value_ = nullptr;
};

}  // namespace kata::s1_04
