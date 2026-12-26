#include "exercise.hpp"
#include "tracked.hpp"
#include <array>
#include <stdexcept>
KATA_TEST(evens_then_odds_each_sorted) { const std::array input{5,2,7,4,3,8}; const std::vector<int> expected{2,4,8,3,5,7}; KATA_CHECK_EQ(kata::s2_06::even_odd_sorted(input),expected); }
KATA_TEST(prefix_checks_stack_boundary_before_access) { const std::array values{3,4}; KATA_CHECK_EQ(kata::s2_06::sum_prefix(values,2),7); bool caught=false; try {(void)kata::s2_06::sum_prefix(values,3);}catch(const std::out_of_range&){caught=true;} KATA_CHECK(caught); }
KATA_MAIN();
