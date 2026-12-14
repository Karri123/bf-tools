#include "brainfuck.hh"

Brainfuck::Brainfuck(const string program)
{
    program_.reserve(program.size());

    for (auto& instruction : program)
    {
        if (!validate_instruction(instruction))
        {
            program_.clear();
            return;
        }

        program_.push_back(static_cast<Instruction>(instruction));
    }
}

Brainfuck::~Brainfuck()
{

}

bool Brainfuck::validate_instruction(const char instruction)
{
    switch (static_cast<Instruction>(instruction))
    {
        case Instruction::MoveRight:
        case Instruction::MoveLeft:
        case Instruction::Increment:
        case Instruction::Decrement:
        case Instruction::Output:
        case Instruction::Input:
        case Instruction::LoopStart:
        case Instruction::LoopEnd:
            return true;
        default:
            return false;
    }
}


