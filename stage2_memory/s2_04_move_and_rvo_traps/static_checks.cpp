#include "exercise.hpp"
#include <type_traits>
static_assert(kata::s2_04::HasText<kata::s2_04::Box&>);
static_assert(std::is_same_v<decltype(kata::s2_04::get_text(std::declval<kata::s2_04::Box&>())),std::string&>);
