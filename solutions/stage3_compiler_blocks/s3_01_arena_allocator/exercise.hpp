#pragma once
#include <cstddef>
#include <memory>
#include <vector>
namespace kata::s3_01 { class Arena { public: explicit Arena(std::size_t block_size=256); Arena(const Arena&)=delete; Arena& operator=(const Arena&)=delete; void* allocate(std::size_t bytes,std::size_t alignment); template<class T,class... A> T* create(A&&... args) { return std::construct_at(static_cast<T*>(allocate(sizeof(T),alignof(T))),static_cast<A&&>(args)...); } void reset() noexcept; private: struct Block { std::unique_ptr<std::byte[]> data; std::size_t size; std::size_t used; }; std::size_t block_size_; std::vector<Block> blocks_; }; }
