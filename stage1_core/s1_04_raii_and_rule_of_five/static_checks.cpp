#include "exercise.hpp"

#include <type_traits>

using kata::s1_04::TrackedOwner;

static_assert(std::is_copy_constructible_v<TrackedOwner>, "复制语义必须可用且独立拥有资源");
static_assert(std::is_copy_assignable_v<TrackedOwner>, "复制赋值必须可用");
static_assert(std::is_nothrow_move_constructible_v<TrackedOwner>, "移动构造应 noexcept");
static_assert(std::is_nothrow_move_assignable_v<TrackedOwner>, "移动赋值应 noexcept");
