#include "exercise.hpp"
#include <stdexcept>
namespace kata::ir::gpu {
ValueState thread_id() noexcept{return {Uniformity::Divergent,std::nullopt};}
ValueState constant(int value) noexcept{return {Uniformity::Uniform,value};}
ValueState arithmetic(ValueState a,ValueState b,char op){if(a.constant&&b.constant){int result=0;switch(op){case '+':result=*a.constant+*b.constant;break;case '-':result=*a.constant-*b.constant;break;case '*':result=(*a.constant)*(*b.constant);break;default:throw std::invalid_argument("unsupported arithmetic op");}return constant(result);}return {a.uniformity==Uniformity::Divergent||b.uniformity==Uniformity::Divergent?Uniformity::Divergent:Uniformity::Uniform,std::nullopt};}
ValueState phi(std::span<const ValueState> values,bool control_is_divergent){if(values.empty())throw std::invalid_argument("phi needs incoming values");bool same_constant=values.front().constant.has_value();for(const auto& v:values){if(v.uniformity==Uniformity::Divergent)return {Uniformity::Divergent,std::nullopt};if(!v.constant||v.constant!=values.front().constant)same_constant=false;}if(same_constant)return values.front();if(control_is_divergent)return {Uniformity::Divergent,std::nullopt};return {Uniformity::Uniform,std::nullopt};}
std::size_t live_value_peak(std::span<const kata::s3_02::BitSet> sets) noexcept{std::size_t peak=0;for(const auto& set:sets)if(set.count()>peak)peak=set.count();return peak;}
}
