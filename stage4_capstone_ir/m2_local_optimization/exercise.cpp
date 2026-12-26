#include "exercise.hpp"
#include <algorithm>
#include <charconv>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
namespace kata::ir {
namespace {
int operand(const std::string& text,const std::unordered_map<std::string,int>& constants) {
    if(!text.empty() && text.front()=='%') { auto it=constants.find(text); if(it==constants.end()) throw std::runtime_error("not a known constant"); return it->second; }
    int value=0; auto [end,error]=std::from_chars(text.data(),text.data()+text.size(),value);
    if(error!=std::errc{} || end!=text.data()+text.size()) throw std::runtime_error("bad operand");
    return value;
}
void eliminate_dead_values(Function& f) {
    bool changed=true;
    while(changed) {
        changed=false; std::unordered_map<std::string,std::size_t> uses;
        for(const auto& block:f.blocks) for(const auto& i:block.instructions) {
            if(!i.a.empty() && i.a.front()=='%') ++uses[i.a];
            if(!i.b.empty() && i.b.front()=='%') ++uses[i.b];
        }
        for(auto& block:f.blocks) {
            auto& code=block.instructions;
            for(auto it=code.begin();it!=code.end();) {
                const bool pure=it->op==Op::Const||it->op==Op::Add||it->op==Op::Sub||it->op==Op::Mul;
                if(pure && uses[it->dst]==0) { it=code.erase(it); changed=true; }
                else ++it;
            }
        }
    }
}
}
void optimize_local(Function& f) {
    for(auto& block:f.blocks) {
        std::unordered_map<std::string,std::string> aliases;
        std::unordered_map<std::string,int> constants;
        std::unordered_map<std::string,std::string> numbers;
        auto resolve=[&](std::string value) { while(aliases.contains(value)) value=aliases[value]; return value; };
        for(auto& i:block.instructions) {
            i.a=resolve(i.a); i.b=resolve(i.b);
            if(i.op==Op::Const) { constants[i.dst]=i.imm; continue; }
            if(i.op!=Op::Add && i.op!=Op::Sub && i.op!=Op::Mul) continue;
            const Op original=i.op; bool known_a=false,known_b=false; int a=0,b=0;
            try { a=operand(i.a,constants); known_a=true; } catch(const std::runtime_error&) {}
            try { b=operand(i.b,constants); known_b=true; } catch(const std::runtime_error&) {}
            if(known_a && known_b) {
                i.imm=original==Op::Add?a+b:original==Op::Sub?a-b:a+b; // TODO: multiplication fold
                i.op=Op::Const; i.a.clear(); i.b.clear(); constants[i.dst]=i.imm;
            } else if(original==Op::Add && i.b=="0") aliases[i.dst]=i.a;
            else if(original==Op::Add && i.a=="0") aliases[i.dst]=i.b;
            else if(original==Op::Mul && i.b=="1") aliases[i.dst]=i.a;
            else if(original==Op::Mul && i.a=="1") aliases[i.dst]=i.b;
            else {
                const std::string key=std::to_string(static_cast<int>(original))+":"+i.a+":"+i.b;
                if(auto found=numbers.find(key);found!=numbers.end()) aliases[i.dst]=found->second;
                else numbers.emplace(key,i.dst);
            }
        }
        for(auto& i:block.instructions) { if(!i.a.empty()) i.a=resolve(i.a); if(!i.b.empty()) i.b=resolve(i.b); }
    }
    eliminate_dead_values(f);
}
std::string interpret(const Function& f) {
    if(f.blocks.empty()) throw std::runtime_error("empty function");
    std::unordered_map<std::string,int> values; std::size_t block=0;
    for(std::size_t step=0;step<10000;++step) {
        const auto& current=f.blocks.at(block); bool jumped=false;
        for(const auto& i:current.instructions) {
            switch(i.op) {
            case Op::Const: values[i.dst]=i.imm; break;
            case Op::Add: values[i.dst]=operand(i.a,values)+operand(i.b,values); break;
            case Op::Sub: values[i.dst]=operand(i.a,values)-operand(i.b,values); break;
            case Op::Mul: values[i.dst]=operand(i.a,values)*operand(i.b,values); break;
            case Op::Ret: return std::to_string(operand(i.a,values))+"\n";
            case Op::Jmp: case Op::Br: {
                const std::string& label=i.op==Op::Jmp?i.yes:(operand(i.a,values)?i.yes:i.no);
                auto target=std::find_if(f.blocks.begin(),f.blocks.end(),[&](const auto& candidate){return candidate.label==label;});
                if(target==f.blocks.end()) throw std::runtime_error("bad branch target");
                block=static_cast<std::size_t>(target-f.blocks.begin()); jumped=true; break;
            }}
            if(jumped) break;
        }
        if(!jumped) throw std::runtime_error("block has no terminator");
    }
    throw std::runtime_error("execution step limit");
}
}
