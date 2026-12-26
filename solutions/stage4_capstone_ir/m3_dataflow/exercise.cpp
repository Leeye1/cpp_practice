#include "exercise.hpp"
#include <stdexcept>
namespace kata::ir::analysis {
Liveness solve_liveness(const std::vector<FlowBlock>& g,std::size_t n) {
    Liveness result; for(std::size_t i=0;i<g.size();++i){result.in.emplace_back(n);result.out.emplace_back(n);}
    bool changed=true; while(changed){changed=false;for(std::size_t rev=g.size();rev>0;--rev){const auto i=rev-1;auto out=kata::s3_02::BitSet{n};for(auto s:g[i].succs)out|=result.in.at(s);auto in=out;for(auto d:g[i].defs)in.reset(d);for(auto u:g[i].uses)in.set(u);if(out!=result.out[i]||in!=result.in[i]){result.out[i]=std::move(out);result.in[i]=std::move(in);changed=true;}}}
    return result;
}
std::vector<kata::s3_02::BitSet> dominators(const std::vector<FlowBlock>& g,std::size_t entry) {
    if(entry>=g.size()) throw std::out_of_range("entry block");
    std::vector<kata::s3_02::BitSet> dom;
    for(std::size_t i=0;i<g.size();++i) {
        dom.emplace_back(g.size());
        if(i==entry) dom[i].set(entry);
        else for(std::size_t b=0;b<g.size();++b) dom[i].set(b);
    }
    bool changed=true;while(changed){changed=false;for(std::size_t b=0;b<g.size();++b){if(b==entry)continue;auto next=kata::s3_02::BitSet{g.size()};if(g[b].preds.empty())next=kata::s3_02::BitSet{g.size()};else{next=dom.at(g[b].preds.front());for(std::size_t p=1;p<g[b].preds.size();++p)next&=dom.at(g[b].preds[p]);}next.set(b);if(next!=dom[b]){dom[b]=std::move(next);changed=true;}}}
    return dom;
}
bool dominates(const std::vector<kata::s3_02::BitSet>& dom,std::size_t a,std::size_t b){return dom.at(b).test(a);}
}
