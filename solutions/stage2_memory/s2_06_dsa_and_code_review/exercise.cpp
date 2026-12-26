#include "exercise.hpp"
#include <algorithm>
#include <stdexcept>
namespace kata::s2_06 {
std::vector<int> even_odd_sorted(std::span<const int> input) { std::vector<int> out(input.begin(),input.end()); auto middle=std::stable_partition(out.begin(),out.end(),[](int x){return x%2==0;}); std::sort(out.begin(),middle); std::sort(middle,out.end()); return out; }
int sum_prefix(std::span<const int> values,std::size_t count) { if(count>values.size()) throw std::out_of_range("prefix exceeds input"); int total=0; for(std::size_t i=0;i<count;++i) total+=values[i]; return total; }
}
