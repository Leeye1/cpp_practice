#pragma once
#include <variant>
namespace kata::s3_03 {
struct VNode { virtual ~VNode()=default; virtual int eval() const=0; };
struct VConst final:VNode { int value; explicit VConst(int v):value(v){} int eval() const override{return value;} };
struct VAdd final:VNode { int lhs,rhs; VAdd(int a,int b):lhs(a),rhs(b){} int eval() const override{return lhs+rhs;} };
struct Const { int value; }; struct Add { int lhs,rhs; }; using Node=std::variant<Const,Add>;
int eval(const Node& node); int virtual_eval(const VNode& node); std::size_t virtual_size(); std::size_t tagged_size();
}
