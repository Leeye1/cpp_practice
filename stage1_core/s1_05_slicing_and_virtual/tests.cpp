#include "exercise.hpp"
#include "tracked.hpp"

#include <memory>

using namespace kata::s1_05;

KATA_TEST(dispatch_preserves_the_dynamic_instruction_type) {
    const AddInstruction add{10, 42};
    KATA_CHECK_EQ(dispatch_opcode(add), 42);
}

KATA_TEST(construction_and_destruction_do_not_dispatch_to_derived_overrides) {
    {
        const AddInstruction add{10, 42};
        KATA_CHECK_EQ(add.dispatch_seen_in_constructor(), 10);
        KATA_CHECK_EQ(add.opcode(), 42);
    }
    KATA_CHECK_EQ(Instruction::dispatch_seen_in_destructor(), 10);
}

KATA_TEST(polymorphic_deletion_releases_derived_members) {
    KATA_CHECK_EQ(AddInstruction::active_scratch_allocations(), 0);
    std::unique_ptr<Instruction> instruction = std::make_unique<AddInstruction>(10, 42);
    KATA_CHECK_EQ(AddInstruction::active_scratch_allocations(), 1);
    instruction.reset();
    KATA_CHECK_EQ(AddInstruction::active_scratch_allocations(), 0);
}

KATA_MAIN();
