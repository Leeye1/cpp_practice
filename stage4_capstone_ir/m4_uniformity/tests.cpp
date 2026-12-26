#include "exercise.hpp"
#include "tracked.hpp"
#include <array>
KATA_TEST(divergent_thread_source_and_phi_merge) { using namespace kata::ir::gpu; KATA_CHECK(thread_id().uniformity==Uniformity::Divergent); const std::array incoming{constant(4),constant(9)}; KATA_CHECK(phi(incoming,true).uniformity==Uniformity::Divergent); KATA_CHECK(phi(incoming,false).uniformity==Uniformity::Uniform); }
KATA_TEST(live_value_peak_counts_set_bits) { kata::s3_02::BitSet a{8},b{8};a.set(0);b.set(2);b.set(3);const std::array sets{a,b};KATA_CHECK_EQ(kata::ir::gpu::live_value_peak(sets),2U); }
KATA_MAIN();
