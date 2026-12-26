#include "exercise.hpp"
#include "tracked.hpp"
KATA_TEST(parser_builds_cfg_drops_unreachable_and_exports_dot) { auto f=kata::ir::parse("entry:\n%a = const 1\njmp exit\ndead:\nret 7\nexit:\nret %a\n");KATA_CHECK_EQ(f.blocks.size(),3U);kata::ir::remove_unreachable(f);KATA_CHECK_EQ(f.blocks.size(),2U);KATA_CHECK(kata::ir::to_dot(f).find("entry\" -> \"exit")!=std::string::npos); }
KATA_MAIN();
