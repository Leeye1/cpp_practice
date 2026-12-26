#include "exercise.hpp"
#include "tracked.hpp"
#include <stdexcept>
KATA_TEST(append_does_not_use_invalidated_iterator) { auto result=kata::s2_05::append_and_read({1}); KATA_CHECK_EQ(result.size(),2U); KATA_CHECK_EQ(result[0],1); KATA_CHECK_EQ(result[1],2); }
KATA_TEST(checked_sum_rejects_overflow) { bool caught=false; try { (void)kata::s2_05::checked_sum(2147483647,1); } catch(const std::overflow_error&) { caught=true; } KATA_CHECK(caught); }
KATA_MAIN();
