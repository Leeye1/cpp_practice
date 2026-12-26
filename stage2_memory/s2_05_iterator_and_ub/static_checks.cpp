#include "exercise.hpp"
#include <type_traits>
static_assert(std::is_same_v<decltype(kata::s2_05::load_word(nullptr)),int>);
