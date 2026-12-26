#include "exercise.hpp"
#include "tracked.hpp"
#include <stdexcept>
KATA_TEST(topological_sort_and_cycle_detection) { kata::s3_04::Graph g;auto a=g.add_block();auto b=g.add_block();auto c=g.add_block();g.add_edge(a,b);g.add_edge(b,c);KATA_CHECK_EQ(g.topological_order().size(),3U);g.add_edge(c,a);bool caught=false;try{(void)g.topological_order();}catch(const std::logic_error&){caught=true;}KATA_CHECK(caught); }
KATA_MAIN();
