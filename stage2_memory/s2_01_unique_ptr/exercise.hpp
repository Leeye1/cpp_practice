#pragma once
// TODO：实现仅可移动的独占所有权类型，并保证移动自赋值安全。

#include <utility>

namespace kata::s2_01 {

template <class T>
class UniquePtr {
public:
    constexpr UniquePtr() noexcept = default;
    explicit UniquePtr(T* ptr) noexcept : ptr_{ptr} {}

    // TODO：当前浅拷贝破坏了独占所有权。
    UniquePtr(const UniquePtr& other) noexcept : ptr_{other.ptr_} {
        other.ptr_ = nullptr;
    }
    UniquePtr& operator=(const UniquePtr& other) noexcept {
        if(this == &other) return *this;

        delete ptr_;
        ptr_ = other.ptr_;
        other.ptr_ = nullptr;
        return *this;
    }

    UniquePtr(UniquePtr&& other) noexcept : ptr_{other.ptr_} {
        other.ptr_ = nullptr;
    }
    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if(this == &other) return *this;

        delete ptr_;
        ptr_ = other.ptr_;
        other.ptr_ = nullptr;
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
