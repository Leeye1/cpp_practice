#include "exercise.hpp"
#include "tracked.hpp"

#include <utility>

using kata::s1_04::TrackedOwner;

KATA_TEST(copy_is_deep_and_lifetimes_are_balanced) {
    kata::LifetimeScope<kata::Tracked> lifetime;
    {
        TrackedOwner original{41};
        TrackedOwner copy{original};
        KATA_CHECK(original.storage_address() != copy.storage_address());
        KATA_CHECK_EQ(kata::Tracked::counters().copy_ctor, 1);
        copy.set(99);
        KATA_CHECK_EQ(original.value(), 41);
        KATA_CHECK_EQ(copy.value(), 99);
    }
    KATA_CHECK_EQ(kata::Tracked::counters().alive(), 0);
}

KATA_TEST(copy_assignment_handles_self_assignment_and_releases_old_value) {
    kata::LifetimeScope<kata::Tracked> lifetime;
    {
        TrackedOwner left{10};
        TrackedOwner right{20};
        const void* original_address = left.storage_address();
        TrackedOwner* left_alias = &left;
        left = *left_alias;
        KATA_CHECK(left.storage_address() == original_address);
        KATA_CHECK_EQ(left.value(), 10);
        left = right;
        KATA_CHECK(left.storage_address() != right.storage_address());
        KATA_CHECK_EQ(left.value(), 20);
        KATA_CHECK_EQ(kata::Tracked::counters().alive(), 2);
    }
    KATA_CHECK_EQ(kata::Tracked::counters().alive(), 0);
}

KATA_TEST(move_transfers_ownership_and_move_self_assignment_is_safe) {
    kata::LifetimeScope<kata::Tracked> lifetime;
    {
        TrackedOwner source{73};
        TrackedOwner destination{5};
        const void* source_address = source.storage_address();
        destination = std::move(source);
        KATA_CHECK(!source.has_value());
        KATA_CHECK(destination.storage_address() == source_address);
        KATA_CHECK_EQ(destination.value(), 73);
        TrackedOwner* destination_alias = &destination;
        destination = std::move(*destination_alias);
        KATA_CHECK(destination.has_value());
        KATA_CHECK_EQ(destination.value(), 73);
        KATA_CHECK_EQ(kata::Tracked::counters().move_ctor, 0);
        KATA_CHECK_EQ(kata::Tracked::counters().move_assign, 0);
    }
    KATA_CHECK_EQ(kata::Tracked::counters().alive(), 0);
}

KATA_MAIN();
