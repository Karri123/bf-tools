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

void Brainfuck::handle_instruction(Instruction instruction,
                                   istream& in,
                                   ostream& out
                                   )
{
    switch (instruction)
    {
    case Instruction::MoveRight:
        move_right();
        break;
    case Instruction::MoveLeft:
        move_left();
        break;
    case Instruction::Increment:
        cell_increment();
        break;
    case Instruction::Decrement:
        cell_decrement();
        break;
    case Instruction::Output:
        output(out);
        break;
    case Instruction::Input:
        input(in);
        break;
    case Instruction::LoopStart:
        loop_start();
        break;
    case Instruction::LoopEnd:
        loop_end();
        break;
    }
}

void Brainfuck::run(istream& in, ostream& out)
{
    while (program_ptr_ < program_.size())
    {
        Instruction instruction = program_.at(program_ptr_);
        handle_instruction(instruction, in, out);
        program_ptr_++;
    }
}


