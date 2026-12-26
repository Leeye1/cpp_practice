#include "exercise.hpp"

#include <type_traits>

static_assert(std::has_virtual_destructor_v<kata::s1_05::Instruction>,
              "通过基类指针删除派生对象时必须调用派生析构函数");
