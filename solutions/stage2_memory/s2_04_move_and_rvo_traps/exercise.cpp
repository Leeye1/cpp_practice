#include "exercise.hpp"
#include <memory>
namespace kata::s2_04 {
Box make_box() { Box local{"compiler"}; return local; }
struct CopyCounted { static inline int copies=0; CopyCounted()=default; CopyCounted(const CopyCounted&) { ++copies; } CopyCounted(CopyCounted&&)=default; };
int const_move_copy_count() { CopyCounted value; const CopyCounted constant=value; CopyCounted result=std::move(constant); (void)result; return CopyCounted::copies; }
int dangling_capture_probe() { auto fn=[value=9] { return value; }; return fn(); }
}
