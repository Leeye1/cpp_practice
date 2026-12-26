#include "exercise.hpp"
#include <queue>
#include <stdexcept>
namespace kata::s3_04 {
BlockId Graph::add_block(){edges_.emplace_back();return edges_.size()-1;}
void Graph::add_edge(BlockId a,BlockId b){if(a>=size()||b>=size())throw std::out_of_range("block id");edges_[a].push_back(b);}
std::vector<BlockId> Graph::topological_order() const {std::vector<std::size_t> in(size());for(const auto& es:edges_)for(auto v:es)++in[v];std::queue<BlockId> q;for(BlockId i=0;i<size();++i)if(in[i]==0)q.push(i);std::vector<BlockId> out;while(!q.empty()){auto u=q.front();q.pop();out.push_back(u);for(auto v:edges_[u])if(--in[v]==0)q.push(v);}if(out.size()!=size())throw std::logic_error("graph contains cycle");return out;}
}
