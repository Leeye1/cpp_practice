#include "exercise.hpp"

namespace kata::s2_02 {

template <class Tag>
Node<Tag>::Node(int value) : marker_{value} {}

template <class Tag>
void Node<Tag>::connect(const std::shared_ptr<Node>& other) {
    partner_ = other;
}

template <class Tag>
bool Node<Tag>::has_live_partner() const {
    return !partner_.expired();
}

template <class Tag>
int Node<Tag>::value() const noexcept {
    return marker_.value();
}

template class Node<::NodeTag>;

}  // namespace kata::s2_02
