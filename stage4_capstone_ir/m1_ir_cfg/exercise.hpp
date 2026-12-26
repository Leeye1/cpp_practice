#pragma once
#include <string>
#include <string_view>
#include <vector>
namespace kata::ir {
enum class Op { Const, Add, Sub, Mul, Br, Jmp, Ret };
struct Instruction { Op op; std::string dst; std::string a,b; int imm=0; std::string yes,no; };
struct BasicBlock { std::string label; std::vector<Instruction> instructions; std::vector<std::size_t> preds,succs; };
struct Function { std::vector<BasicBlock> blocks; };
Function parse(std::string_view text);
void build_cfg(Function& f);
void remove_unreachable(Function& f);
std::string to_dot(const Function& f);
}
