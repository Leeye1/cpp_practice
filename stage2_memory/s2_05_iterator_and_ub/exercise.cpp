#include "exercise.hpp"
#include <limits>
#include <stdexcept>
namespace kata::s2_05 {
std::vector<int> append_and_read(std::vector<int> values) { values.reserve(1); values.push_back(1); int* first=&values[0]; values.push_back(2); return {*first,values[1]}; }
int load_word(const int* p) { return *p; }
int checked_sum(int a,int b) { if ((b>0 && a>std::numeric_limits<int>::max()-b)||(b<0 && a<std::numeric_limits<int>::min()-b)) throw std::overflow_error("signed addition overflow"); return a+b; }
}
