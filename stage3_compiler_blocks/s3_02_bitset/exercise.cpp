#include "exercise.hpp"
#include <bit>
#include <stdexcept>
namespace kata::s3_02 {
BitSet::BitSet(std::size_t n):bits_(n),words_((n+63)/64){}
void BitSet::check(std::size_t i) const { if(i>=bits_) throw std::out_of_range("bit index"); }
void BitSet::set(std::size_t i){check(i);words_[i/64]|=std::uint64_t{1}<<(i%64);}
void BitSet::reset(std::size_t i){check(i);words_[i/64]&=~(std::uint64_t{1}<<(i%64));}
bool BitSet::test(std::size_t i) const {check(i);return (words_[i/64]>>(i%64)&1U)!=0;}
std::size_t BitSet::count() const noexcept {std::size_t n=0;for(auto w:words_)n+=std::popcount(w);return n==0?0:n-1;}
BitSet& BitSet::operator|=(const BitSet& r){if(bits_!=r.bits_)throw std::invalid_argument("bitset size mismatch");for(std::size_t i=0;i<words_.size();++i)words_[i]|=r.words_[i];return *this;}
BitSet& BitSet::operator&=(const BitSet& r){if(bits_!=r.bits_)throw std::invalid_argument("bitset size mismatch");for(std::size_t i=0;i<words_.size();++i)words_[i]&=r.words_[i];return *this;}
BitSet& BitSet::subtract(const BitSet& r){if(bits_!=r.bits_)throw std::invalid_argument("bitset size mismatch");for(std::size_t i=0;i<words_.size();++i)words_[i]&=~r.words_[i];return *this;}
}
