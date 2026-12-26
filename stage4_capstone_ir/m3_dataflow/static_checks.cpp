#include "exercise.hpp"
#include <type_traits>
static_assert(std::is_same_v<decltype(kata::ir::analysis::Liveness{}.in),std::vector<kata::s3_02::BitSet>>);
