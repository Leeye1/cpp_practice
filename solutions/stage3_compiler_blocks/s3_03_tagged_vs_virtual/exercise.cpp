#include "exercise.hpp"
#include <type_traits>
#include <variant>
namespace kata::s3_03 {
int eval(const Node& n){return std::visit([](const auto& x)->int{using T=std::decay_t<decltype(x)>;if constexpr(std::is_same_v<T,Const>)return x.value;else return x.lhs+x.rhs;},n);}
int virtual_eval(const VNode& n){return n.eval();}
std::size_t virtual_size(){return sizeof(VNode*)+sizeof(VConst);}
std::size_t tagged_size(){return sizeof(Node);}
}
