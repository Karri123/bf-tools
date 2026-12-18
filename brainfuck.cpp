#include "brainfuck.hh"
#include "config.hh"


Brainfuck::Brainfuck(const string program)
{
    program_.reserve(program.size());

    for (auto& ch : program)
    {

        Instruction instruction = Instruction(ch);
        if (instruction == NoInstruction)
        {
            program_.clear();
            return;
        }

        program_.push_back(instruction);
    }

    reset();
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

void Brainfuck::move_left()
{
    cell_ptr_ = (cell_ptr_ + CELL_COUNT - 1) % CELL_COUNT;
}

void Brainfuck::move_right()
{
    cell_ptr_ = (cell_ptr_ + 1) % CELL_COUNT;
}

void Brainfuck::input(istream& in)
{
    auto& cell = cells_.at(cell_ptr_);
    cell = static_cast<uint8_t>(in.get());
}

void Brainfuck::output(ostream& output)
{
    output << cells_.at(cell_ptr_);
}

void Brainfuck::loop_start()
{
    if (cells_.at(cell_ptr_) != 0)
        return;

    int depth = 1;

    while (depth > 0)
    {
        Instruction instruction = program_.at(++program_ptr_);

        if (instruction == LoopStart)
            depth++;
        else if (instruction == LoopEnd)
            depth--;
    }
}

void Brainfuck::loop_end()
{
    if (cells_.at(cell_ptr_) == 0)
        return;

    int depth = 1;

    while (depth > 0)
    {
        Instruction instruction = program_.at(--program_ptr_);

        if (instruction == LoopStart)
            depth--;
        else if (instruction == LoopEnd)
            depth++;
    }
}

void Brainfuck::handle_instruction(Instruction instruction,
                                   istream& in,
                                   ostream& out
                                   )
{
    Instruction_type type = instruction.get_type();
    switch (type)
    {
    case Instruction_type::MoveRight:
        move_right();
        break;
    case Instruction_type::MoveLeft:
        move_left();
        break;
    case Instruction_type::Increment:
        cell_increment();
        break;
    case Instruction_type::Decrement:
        cell_decrement();
        break;
    case Instruction_type::Output:
        output(out);
        break;
    case Instruction_type::Input:
        input(in);
        break;
    case Instruction_type::LoopStart:
        loop_start();
        break;
    case Instruction_type::LoopEnd:
        loop_end();
        break;
    default:
        break;
    }
}

void Brainfuck::reset()
{
    cells_ = vector<uint8_t>(CELL_COUNT, 0);
    cell_ptr_ = 0;
    program_ptr_ = 0;
}

bool Brainfuck::run(istream& in, ostream& out)
{
    if (program_ptr_ < program_.size())
    {
        Instruction instruction = program_.at(program_ptr_);
        handle_instruction(instruction, in, out);
        program_ptr_++;
        return true;
    }

    return false;
}


