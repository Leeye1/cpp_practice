#include "exercise.hpp"
#include <cstdint>
#include <new>
#include <stdexcept>
namespace kata::s3_01 {
Arena::Arena(std::size_t n):block_size_(n){}
void* Arena::allocate(std::size_t bytes,std::size_t alignment) { if(alignment==0 || (alignment&(alignment-1))!=0) throw std::invalid_argument("alignment must be power of two"); auto fit=[&](Block& b)->void* { const auto base=reinterpret_cast<std::uintptr_t>(b.data.get()); const auto current=base+b.used; const auto aligned=(current+alignment-1)&~(static_cast<std::uintptr_t>(alignment)-1); const auto offset=static_cast<std::size_t>(aligned-base); if(offset>b.size || bytes>b.size-offset) return nullptr; b.used=offset+bytes; return reinterpret_cast<void*>(aligned); }; if(!blocks_.empty()) if(void* p=fit(blocks_.back())) return p; const std::size_t size=bytes+alignment>block_size_?bytes+alignment:block_size_; blocks_.push_back({std::make_unique<std::byte[]>(size),size,0}); return fit(blocks_.back()); }
void Arena::reset() noexcept { blocks_.clear(); }
}
