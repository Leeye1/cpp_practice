#pragma once
// s1_05 · 对象切片、虚析构与构造/析构期虚调用
// TODO：修复按值传递导致的切片，并给多态基类提供正确的销毁契约。

#include <memory>

namespace kata::s1_05 {

class Instruction {
public:
    explicit Instruction(int base_opcode);
    // TODO：多态基类的析构函数需要满足正确的动态销毁语义。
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
    // 若通过缺少虚析构的 Instruction* 删除，Derived 的成员析构不会执行。
    std::unique_ptr<int[]> scratch_;
    inline static int active_scratch_allocations_ = 0;
};

// TODO：改用不会切片的参数形式，同时保留动态分发。
int dispatch_opcode(const Instruction& instruction);

}  // namespace kata::s1_05
