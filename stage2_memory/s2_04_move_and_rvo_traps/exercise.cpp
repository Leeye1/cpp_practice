#include "exercise.hpp"

#include <memory>
#include <utility>

namespace kata::s2_04 {

template <class T>
// 左值转右值
T&& force_move(T& value) {
    return static_cast<T&&>(value);
}

Box make_box() {
    Box local{"compiler"};
    //发生移动构建
    // return force_move(local);
    return local;
}

struct CopyCounted {
    static inline int copies = 0;

    CopyCounted() = default;
    CopyCounted(const CopyCounted&) { ++copies; }//拷贝构造函数
    CopyCounted(CopyCounted&&) = default;
};

int const_move_copy_count() {
    CopyCounted value;
    const CopyCounted constant = value;
    //这里实际匹配的是拷贝构造函数
    CopyCounted result = std::move(constant);
    (void)result;
    return CopyCounted::copies;
}

int dangling_capture_probe() {
    auto fn = [ptr = std::make_unique<int>(9)] { return *ptr; };
    return fn();
}

}  // namespace kata::s2_04
