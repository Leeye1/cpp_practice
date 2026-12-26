#include "exercise.hpp"
#include "tracked.hpp"
KATA_TEST(bitset_sets_counts_and_differences) { kata::s3_02::BitSet a{130},b{130}; a.set(0);a.set(64);a.set(129);b.set(64); KATA_CHECK_EQ(a.count(),3U); a.subtract(b); KATA_CHECK(!a.test(64)); KATA_CHECK(a.test(129)); }
KATA_MAIN();
