#include "exercise.hpp"
#include "tracked.hpp"
#include <new>
#include <type_traits>
namespace kata::s2_03 {
template<class T> void Vector<T>::clear_storage() noexcept { for (std::size_t i=size_; i>0; --i) std::destroy_at(data_+i-1); ::operator delete(data_, std::align_val_t{alignof(T)}); data_=nullptr; size_=capacity_=0; }
template<class T> void Vector<T>::grow() {
    const std::size_t next=capacity_==0?1:capacity_*2;
    T* fresh=static_cast<T*>(::operator new(next*sizeof(T),std::align_val_t{alignof(T)}));
    std::size_t built=0;
    try { for (;built<size_;++built) std::construct_at(fresh+built,std::move_if_noexcept(data_[built])); }
    catch (...) { while(built) std::destroy_at(fresh+--built); ::operator delete(fresh,std::align_val_t{alignof(T)}); throw; }
    for(std::size_t i=size_;i>0;--i) std::destroy_at(data_+i-1);
    ::operator delete(data_,std::align_val_t{alignof(T)}); data_=fresh; capacity_=next;
}
template<class T> void Vector<T>::emplace_back(const T& value) { if(size_==capacity_) grow(); std::construct_at(data_+size_,value); ++size_; }
template class Vector<kata::Tracked>;
template class Vector<kata::TrackedMayThrowMove<struct ThrowingMoveTag>>;
}
