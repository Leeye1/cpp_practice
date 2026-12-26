#include "exercise.hpp"
#include "tracked.hpp"

#include <utility>

using kata::s2_01::UniquePtr;

KATA_TEST(ownership_move_clears_source_and_preserves_value) {
    UniquePtr<int> source{new int{17}};
    UniquePtr<int> destination{std::move(source)};
    KATA_CHECK(!source);
    KATA_CHECK(destination);
    KATA_CHECK_EQ(*destination, 17);
}

KATA_TEST(move_assignment_releases_previous_owner_and_handles_self_move) {
    UniquePtr<int> first{new int{3}};
    UniquePtr<int> second{new int{8}};
    int* address = second.get();
    first = std::move(second);
    KATA_CHECK(!second);
    KATA_CHECK(first.get() == address);
    KATA_CHECK_EQ(*first, 8);

    UniquePtr<int>* alias = &first;
    first = std::move(*alias);
    KATA_CHECK(first.get() == address);
    KATA_CHECK_EQ(*first, 8);
}

KATA_MAIN();
