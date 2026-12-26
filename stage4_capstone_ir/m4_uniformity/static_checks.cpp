#include "exercise.hpp"
#include <type_traits>
static_assert(std::is_same_v<decltype(kata::ir::gpu::thread_id()),kata::ir::gpu::ValueState>);
