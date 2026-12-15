#include "brainfuck.hh"
#include "config.hh"


Brainfuck::Brainfuck(const string program)
{
    program_.reserve(program.size());

    for (auto& instruction : program)
    {
        if (!is_valid(instruction))
        {
            program_.clear();
            return;
        }

        program_.push_back(static_cast<Instruction>(instruction));
    }

    cells_ = vector<uint8_t>(CELL_COUNT, 0);
}

Brainfuck::~Brainfuck()
{

}

void Brainfuck::cell_decrement()
{
    auto& cell = cells_.at(cell_ptr_);
    cell--;
}

void Brainfuck::cell_increment()
{
    auto& cell = cells_.at(cell_ptr_);
    cell++;
}



void Brainfuck::output(ostream &output)
{
    output << cells_.at(cell_ptr_);
}

bool Brainfuck::program_increment()
{
    if (program_ptr_ == program_.size() - 1)
    {
        return false;
    }

    program_ptr_++;
    return true;
}

bool Brainfuck::program_decrement()
{
    if (program_ptr_ == 0)
    {
        return false;
    }

    program_ptr_--;
    return true;
}

Instruction Brainfuck::get_instruction()
{
    return program_.at(program_ptr_);
}

bool Brainfuck::is_valid(const char instruction)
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


