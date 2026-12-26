#include "exercise.hpp"

#include <memory>
#include <utility>

namespace kata::s2_04 {

template <class T>
T&& force_move(T& value) {
    return static_cast<T&&>(value);
}

Box make_box() {
    Box local{"compiler"};
    return force_move(local);
}

struct CopyCounted {
    static inline int copies = 0;

    CopyCounted() = default;
    CopyCounted(const CopyCounted&) { ++copies; }
    CopyCounted(CopyCounted&&) = default;
};

int const_move_copy_count() {
    CopyCounted value;
    const CopyCounted constant = value;
    CopyCounted result = std::move(constant);
    (void)result;
    return CopyCounted::copies;
}

int dangling_capture_probe() {
    auto fn = [&value = *std::make_unique<int>(9)] { return value; };
    return fn();
}

}  // namespace kata::s2_04
