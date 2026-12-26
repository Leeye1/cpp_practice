#pragma once
// TODO：非拥有的反向边应使用弱引用，避免共享所有权环。

#include "tracked.hpp"
#include <memory>

struct NodeTag;

namespace kata::s2_02 {

template <class Tag>
class Node {
public:
    explicit Node(int value);
    void connect(const std::shared_ptr<Node>& other);
    [[nodiscard]] bool has_live_partner() const;
    [[nodiscard]] int value() const noexcept;

private:
    kata::TrackedFor<Tag> marker_;
    std::shared_ptr<Node> partner_;
};

}  // namespace kata::s2_02
