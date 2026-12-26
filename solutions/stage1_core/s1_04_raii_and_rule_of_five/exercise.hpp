#pragma once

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
    void swap(TrackedOwner& other) noexcept;
    kata::Tracked* value_ = nullptr;
};

}  // namespace kata::s1_04
