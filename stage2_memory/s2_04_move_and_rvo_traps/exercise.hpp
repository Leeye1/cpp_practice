#pragma once
#include <string>
#include <type_traits>
#include <utility>
namespace kata::s2_04 {

struct Box {
    std::string text;
};

Box make_box();

template <class T>
constexpr decltype(auto) forward_value(T&& value) {
    return static_cast<T&&>(value);
}

template <class T>
concept HasText = requires(T&& value) {
    std::forward<T>(value).text;
};

template <HasText T>
decltype(auto) get_text(T&& box) {
    return (std::forward<T>(box).text);
}

int const_move_copy_count();
int dangling_capture_probe();

} // namespace kata::s2_04
