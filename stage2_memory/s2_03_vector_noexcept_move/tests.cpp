#include "exercise.hpp"
#include "tracked.hpp"
using kata::s2_03::Vector;
KATA_TEST(noexcept_move_growth_moves_existing_elements) { kata::Tracked::reset(); { Vector<kata::Tracked> v; kata::Tracked x{1}; v.emplace_back(x); kata::Tracked::reset(); v.emplace_back(x); KATA_CHECK_EQ(kata::Tracked::counters().copy_ctor,1); KATA_CHECK_EQ(kata::Tracked::counters().move_ctor,1); KATA_CHECK_EQ(v.size(),2U); } }
KATA_TEST(potentially_throwing_move_uses_copy_fallback) { using T=kata::TrackedMayThrowMove<kata::s2_03::ThrowingMoveTag>; T::reset(); { Vector<T> v; T x{1}; v.emplace_back(x); T::reset(); v.emplace_back(x); KATA_CHECK_EQ(T::counters().copy_ctor,2); KATA_CHECK_EQ(T::counters().move_ctor,0); } }
KATA_MAIN();
