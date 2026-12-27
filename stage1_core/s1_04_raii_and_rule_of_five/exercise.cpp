#include "exercise.hpp"

namespace kata::s1_04 {

TrackedOwner::TrackedOwner(int value) : value_{new kata::Tracked(value)} {}

// TODO：当前实现复制了所有权指针，没有复制被拥有的对象。
TrackedOwner::TrackedOwner(const TrackedOwner& other) : value_{other.value_ ? new kata::Tracked(*other.value_) : nullptr} {}

TrackedOwner& TrackedOwner::operator=(const TrackedOwner& other) {
    // TODO：处理已拥有资源、自赋值和分配失败。
    // Self assignment
    if(this == &other) {
        return *this;
    }
    kata::Tracked* new_value = other.value_ ? new kata::Tracked(*other.value_) : nullptr;

    delete value_; //对nullptr delete不违法
    value_ = new_value;
    return *this;
}

TrackedOwner::TrackedOwner(TrackedOwner&& other) noexcept : value_{other.value_} {
    // TODO：移动后源对象必须不再拥有该资源。
    other.value_ = nullptr; //悬空
}

TrackedOwner& TrackedOwner::operator=(TrackedOwner&& other) noexcept {
    // TODO：释放旧资源、转移所有权并处理移动自赋值。
    if(this == &other) return *this;

    delete value_;
    value_ = other.value_;
    other.value_ = nullptr;

    return *this;
}

TrackedOwner::~TrackedOwner() { delete value_; }

bool TrackedOwner::has_value() const noexcept { return value_ != nullptr; }

int TrackedOwner::value() const noexcept { return value_ == nullptr ? -1 : value_->value(); }

void TrackedOwner::set(int value) {
    if (value_ == nullptr) {
        value_ = new kata::Tracked(value);
    } else {
        *value_ = kata::Tracked(value);
    }
}

const void* TrackedOwner::storage_address() const noexcept { return value_; }

}  // namespace kata::s1_04
