#include "exercise.hpp"
#include "tracked.hpp"
#include <cstdint>
KATA_TEST(arena_honors_requested_alignment_and_returns_distinct_addresses) { kata::s3_01::Arena a{128}; void* x=a.allocate(3,1); void* y=a.allocate(16,16); KATA_CHECK(x!=nullptr); KATA_CHECK_EQ(reinterpret_cast<std::uintptr_t>(y)%16,0U); KATA_CHECK(x!=y); }
KATA_MAIN();
