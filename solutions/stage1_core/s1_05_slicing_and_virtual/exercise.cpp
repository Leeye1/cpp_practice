#include "exercise.hpp"

namespace kata::s1_05 {

Instruction::Instruction(int base_opcode)
    : base_opcode_{base_opcode}, constructor_dispatch_{opcode()} {}

Instruction::~Instruction() { destructor_dispatch_ = opcode(); }

int Instruction::opcode() const { return base_opcode_; }

int Instruction::dispatch_seen_in_constructor() const noexcept { return constructor_dispatch_; }

int Instruction::dispatch_seen_in_destructor() noexcept { return destructor_dispatch_; }

AddInstruction::AddInstruction(int base_opcode, int derived_opcode)
    : Instruction{base_opcode}, derived_opcode_{derived_opcode}, scratch_{new int[32]{}} {
    ++active_scratch_allocations_;
}

AddInstruction::~AddInstruction() { --active_scratch_allocations_; }

int AddInstruction::opcode() const { return derived_opcode_; }

int AddInstruction::active_scratch_allocations() noexcept { return active_scratch_allocations_; }

int dispatch_opcode(const Instruction& instruction) { return instruction.opcode(); }

}  // namespace kata::s1_05
