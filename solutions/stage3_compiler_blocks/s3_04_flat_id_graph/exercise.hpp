#pragma once
#include <cstddef>
#include <vector>
namespace kata::s3_04 { using BlockId=std::size_t; class Graph { public: BlockId add_block(); void add_edge(BlockId from,BlockId to); [[nodiscard]] std::vector<BlockId> topological_order() const; [[nodiscard]] std::size_t size() const noexcept{return edges_.size();} private: std::vector<std::vector<BlockId>> edges_; }; }
