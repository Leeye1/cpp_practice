#include "exercise.hpp"

#include <memory>
#include <type_traits>

struct StaticNodeTag;
using StaticNode = kata::s2_02::Node<StaticNodeTag>;
static_assert(std::is_destructible_v<StaticNode>);
static_assert(std::is_same_v<decltype(std::declval<const StaticNode&>().has_live_partner()), bool>);
