#include "exercise.hpp"
#include "tracked.hpp"
KATA_TEST(both_dispatch_models_compute_same_small_operation) { kata::s3_03::VAdd v{2,3}; KATA_CHECK_EQ(kata::s3_03::virtual_eval(v),5); KATA_CHECK_EQ(kata::s3_03::eval(kata::s3_03::Add{2,3}),5); KATA_CHECK(kata::s3_03::tagged_size()>0); }
KATA_MAIN();
