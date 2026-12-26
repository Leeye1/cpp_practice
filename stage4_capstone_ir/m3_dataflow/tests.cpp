#include "exercise.hpp"
#include "tracked.hpp"
KATA_TEST(worklist_equations_converge_for_liveness) { using kata::ir::analysis::FlowBlock; std::vector<FlowBlock> g(3);g[0].defs={0};g[0].succs={1,2};g[1].preds={0};g[1].uses={0};g[2].preds={0};g[2].uses={1};auto live=kata::ir::analysis::solve_liveness(g,2);KATA_CHECK(live.in[0].test(1));KATA_CHECK(!live.in[0].test(0)); }
KATA_TEST(dominator_sets_intersect_predecessor_paths) { using kata::ir::analysis::FlowBlock;std::vector<FlowBlock> g(4);g[0].succs={1,2};g[1].preds={0};g[1].succs={3};g[2].preds={0};g[2].succs={3};g[3].preds={1,2};auto dom=kata::ir::analysis::dominators(g,0);KATA_CHECK(kata::ir::analysis::dominates(dom,0,3));KATA_CHECK(!kata::ir::analysis::dominates(dom,1,3)); }
KATA_MAIN();
