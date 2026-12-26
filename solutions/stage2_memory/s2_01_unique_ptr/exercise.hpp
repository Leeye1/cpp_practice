#pragma once

#include <utility>

namespace kata::s2_01 {

template <class T>
class UniquePtr {
public:
    constexpr UniquePtr() noexcept = default;
    explicit UniquePtr(T* ptr) noexcept : ptr_{ptr} {}
    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;
    UniquePtr(UniquePtr&& other) noexcept : ptr_{std::exchange(other.ptr_, nullptr)} {}
    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if (this != &other) {
            delete ptr_;
            ptr_ = std::exchange(other.ptr_, nullptr);
        }
        return *this;
    }
    ~UniquePtr() { delete ptr_; }

    [[nodiscard]] T* get() const noexcept { return ptr_; }
    [[nodiscard]] T& operator*() const noexcept { return *ptr_; }
    [[nodiscard]] T* operator->() const noexcept { return ptr_; }
    [[nodiscard]] explicit operator bool() const noexcept { return ptr_ != nullptr; }

private:
    T* ptr_ = nullptr;
};

}  // namespace kata::s2_01
