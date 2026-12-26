#include "exercise.hpp"

#include <type_traits>

using kata::s2_01::UniquePtr;

#ifdef KATA_COMPILE_FAIL
void copying_an_owner_must_not_compile() {
    UniquePtr<int> first{new int{1}};
    UniquePtr<int> second{first};
    static_cast<void>(second);
}
#else
static_assert(sizeof(UniquePtr<int>) >= sizeof(int*));
#endif
