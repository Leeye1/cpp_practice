#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
namespace kata::s3_02 { class BitSet { public: explicit BitSet(std::size_t bits=0); void set(std::size_t i); void reset(std::size_t i); [[nodiscard]] bool test(std::size_t i) const; [[nodiscard]] std::size_t count() const noexcept; BitSet& operator|=(const BitSet& rhs); BitSet& operator&=(const BitSet& rhs); BitSet& subtract(const BitSet& rhs); friend bool operator==(const BitSet&,const BitSet&)=default; private: std::size_t bits_; std::vector<std::uint64_t> words_; void check(std::size_t i) const; }; }
