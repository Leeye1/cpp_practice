#include "exercise.hpp"
#include "tracked.hpp"
KATA_TEST(local_optimization_preserves_interpreted_output) { auto before=kata::ir::parse("entry:\n%a = const 4\n%b = add %a 0\n%c = mul %b 1\n%d = add %c 3\nret %d\n");auto after=before;auto out=kata::ir::interpret(before);kata::ir::optimize_local(after);KATA_CHECK_EQ(kata::ir::interpret(after),out);KATA_CHECK(after.blocks[0].instructions.size()<before.blocks[0].instructions.size()); }
KATA_TEST(branch_execution_matches_reference_result) { auto f=kata::ir::parse("entry:\n%flag = const 1\nbr %flag yes no\nyes:\nret 9\nno:\nret 2\n");KATA_CHECK_EQ(kata::ir::interpret(f),std::string{"9\n"}); }
KATA_TEST(value_numbering_reuses_repeated_expression) { auto f=kata::ir::parse("entry:\n%x = add %input 7\n%y = add %input 7\nret %y\n");kata::ir::optimize_local(f);KATA_CHECK_EQ(f.blocks[0].instructions.size(),2U);KATA_CHECK_EQ(f.blocks[0].instructions[1].a,std::string{"%x"}); }
KATA_TEST(dead_code_elimination_preserves_values_used_in_successor_blocks) { auto f=kata::ir::parse("entry:\n%x = const 11\njmp exit\nexit:\nret %x\n");auto expected=kata::ir::interpret(f);kata::ir::optimize_local(f);KATA_CHECK_EQ(kata::ir::interpret(f),expected); }
KATA_MAIN();
