#include "exercise.hpp"
#include "tracked.hpp"

#include <memory>

struct NodeTag;
using Node = kata::s2_02::Node<NodeTag>;
using Marker = kata::TrackedFor<NodeTag>;

KATA_TEST(non_owning_back_edge_does_not_keep_a_cycle_alive) {
    kata::LifetimeScope<Marker> lifetime;
    std::weak_ptr<Node> first_observer;
    std::weak_ptr<Node> second_observer;
    {
        auto first = std::make_shared<Node>(1);
        auto second = std::make_shared<Node>(2);
        first->connect(second);
        second->connect(first);
        first_observer = first;
        second_observer = second;
        KATA_CHECK(first->has_live_partner());
        KATA_CHECK(second->has_live_partner());
        KATA_CHECK_EQ(first->value(), 1);
    }
    KATA_CHECK(first_observer.expired());
    KATA_CHECK(second_observer.expired());
    KATA_CHECK_EQ(Marker::counters().alive(), 0);
}

KATA_MAIN();
