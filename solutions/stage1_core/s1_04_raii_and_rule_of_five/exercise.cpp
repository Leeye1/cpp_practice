#include "exercise.hpp"

#include <utility>

namespace kata::s1_04 {

TrackedOwner::TrackedOwner(int value) : value_{new kata::Tracked(value)} {}

TrackedOwner::TrackedOwner(const TrackedOwner& other)
    : value_{other.value_ == nullptr ? nullptr : new kata::Tracked(*other.value_)} {}

TrackedOwner& TrackedOwner::operator=(const TrackedOwner& other) {
    if (this != &other) {
        TrackedOwner copy{other};
        swap(copy);
    }
    return *this;
}

TrackedOwner::TrackedOwner(TrackedOwner&& other) noexcept
    : value_{std::exchange(other.value_, nullptr)} {}

TrackedOwner& TrackedOwner::operator=(TrackedOwner&& other) noexcept {
    if (this != &other) {
        delete value_;
        value_ = std::exchange(other.value_, nullptr);
    }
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

void TrackedOwner::swap(TrackedOwner& other) noexcept { std::swap(value_, other.value_); }

}  // namespace kata::s1_04
