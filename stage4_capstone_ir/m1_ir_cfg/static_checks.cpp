#include "exercise.hpp"
#include <type_traits>
static_assert(std::is_move_constructible_v<kata::ir::Function>);
