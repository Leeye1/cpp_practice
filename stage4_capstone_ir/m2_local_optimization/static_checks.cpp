#include "exercise.hpp"
#include <type_traits>
static_assert(std::is_same_v<decltype(kata::ir::interpret(std::declval<const kata::ir::Function&>())),std::string>);
