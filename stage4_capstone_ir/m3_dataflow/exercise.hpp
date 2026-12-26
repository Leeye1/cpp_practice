#pragma once
#include "../../stage3_compiler_blocks/s3_02_bitset/exercise.hpp"
#include <cstddef>
#include <vector>
namespace kata::ir::analysis {
struct FlowBlock { std::vector<std::size_t> uses,defs,succs,preds; };
struct Liveness { std::vector<kata::s3_02::BitSet> in,out; };
Liveness solve_liveness(const std::vector<FlowBlock>& graph,std::size_t values);
std::vector<kata::s3_02::BitSet> dominators(const std::vector<FlowBlock>& graph,std::size_t entry);
bool dominates(const std::vector<kata::s3_02::BitSet>& dom,std::size_t a,std::size_t b);
}
