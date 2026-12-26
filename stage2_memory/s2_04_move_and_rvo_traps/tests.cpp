#include "exercise.hpp"
#include "tracked.hpp"
#include <string>
KATA_TEST(box_return_and_forwarding_preserve_value_category) { KATA_CHECK_EQ(kata::s2_04::make_box().text,std::string{"compiler"}); std::string s="ir"; KATA_CHECK_EQ(kata::s2_04::get_text(kata::s2_04::Box{s}),std::string{"ir"}); }
KATA_TEST(const_move_and_capture_lifetime_are_checked) { KATA_CHECK_EQ(kata::s2_04::const_move_copy_count(),2); KATA_CHECK_EQ(kata::s2_04::dangling_capture_probe(),9); }
KATA_MAIN();
