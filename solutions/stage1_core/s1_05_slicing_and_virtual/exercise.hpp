#pragma once

#include <memory>

namespace kata::s1_05 {

class Instruction {
public:
    explicit Instruction(int base_opcode);
    virtual ~Instruction();
    virtual int opcode() const;
    [[nodiscard]] int dispatch_seen_in_constructor() const noexcept;
    [[nodiscard]] static int dispatch_seen_in_destructor() noexcept;

private:
    int base_opcode_;
    int constructor_dispatch_;
    inline static int destructor_dispatch_ = -1;
};

class AddInstruction final : public Instruction {
public:
    AddInstruction(int base_opcode, int derived_opcode);
    ~AddInstruction();
    int opcode() const override;
    [[nodiscard]] static int active_scratch_allocations() noexcept;

private:
    int derived_opcode_;
    std::unique_ptr<int[]> scratch_;
    inline static int active_scratch_allocations_ = 0;
};

int dispatch_opcode(const Instruction& instruction);

}  // namespace kata::s1_05
