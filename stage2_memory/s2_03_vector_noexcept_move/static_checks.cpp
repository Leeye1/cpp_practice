#include "exercise.hpp"
#include "tracked.hpp"
#include <type_traits>
static_assert(!std::is_copy_constructible_v<kata::s2_03::Vector<kata::Tracked>>);
static_assert(std::is_nothrow_move_constructible_v<kata::s2_03::Vector<kata::Tracked>>);
