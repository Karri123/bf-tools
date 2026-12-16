#include "instruction.hh"

Instruction::Instruction(const char instruction)
{
    switch (static_cast<Instruction_type>(instruction))
    {
    case Instruction_type::MoveRight:
        instruction_ = MoveRight;
        break;
    case Instruction_type::MoveLeft:
        instruction_ = MoveLeft;
        break;
    case Instruction_type::Increment:
        instruction_ = Increment;
        break;
    case Instruction_type::Decrement:
        instruction_ = Decrement;
        break;
    case Instruction_type::Output:
        instruction_ = Output;
        break;
    case Instruction_type::Input:
        instruction_ = Input;
        break;
    case Instruction_type::LoopStart:
        instruction_ = LoopStart;
        break;
    case Instruction_type::LoopEnd:
        instruction_ = LoopEnd;
        break;
    default:
        instruction_ = NoInstruction;
    }
}

Instruction::~Instruction()
{

}

Instruction_type Instruction::get_type()
{
    return instruction_;
}

bool Instruction::operator==(Instruction_type& instruction)
{
    return instruction_ == instruction;
}

bool Instruction::operator!=(Instruction_type& instruction)
{
    return instruction_ != instruction;
}

bool Instruction::operator==(Instruction& instruction)
{
    return instruction_ == instruction.get_type();
}

bool Instruction::operator!=(Instruction& instruction)
{
    return instruction_ != instruction.get_type();
}
