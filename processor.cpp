#include "processor.hh"


Processor::Processor()
{
    reset();
}

Processor::~Processor()
{

}

void Processor::cell_decrement()
{
    auto& cell = cells_.at(data_pointer_);
    cell--;
}

void Processor::cell_increment()
{
    auto& cell = cells_.at(data_pointer_);
    cell++;
}

void Processor::move_left()
{
    data_pointer_ = (data_pointer_ + CELL_COUNT - 1) % CELL_COUNT;
}

void Processor::move_right()
{
    data_pointer_ = (data_pointer_ + 1) % CELL_COUNT;
}

void Processor::input(istream& in)
{
    state_ = Waiting;
    auto& cell = cells_.at(data_pointer_);
    cell = static_cast<uint8_t>(in.get());
    state_ = Running;
}

void Processor::output(ostream& output)
{
    output << cells_.at(data_pointer_);
}

void Processor::loop_start()
{
    if (cells_.at(data_pointer_) != 0)
        return;

    int depth = 1;

    while (depth > 0)
    {
        Instruction instruction = program_.at(++current_instruction_);

        if (instruction == LoopStart)
            depth++;
        else if (instruction == LoopEnd)
            depth--;
    }
}

void Processor::loop_end()
{
    if (cells_.at(data_pointer_) == 0)
        return;

    int depth = 1;

    while (depth > 0)
    {
        Instruction instruction = program_.at(--current_instruction_);

        if (instruction == LoopStart)
            depth--;
        else if (instruction == LoopEnd)
            depth++;
    }
}

void Processor::handle_instruction(Instruction instruction,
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
    default:
        break;
    }
}


State Processor::step(istream& in, ostream& out)
{
    if (current_instruction_ >= program_.size())
    {
        state_ = Finished;
        return state_;
    }

    handle_instruction(program_.at(current_instruction_), in, out);
    current_instruction_++;

    state_ = Running;
    return state_;
}

bool Processor::load(Brainfuck program)
{
    reset();
    for (auto& instruction : program.get_program())
    {
        program_.push_back(instruction);
    }

    if (program_.empty())
    {
        return false;
    }

    return true;
}

void Processor::reset()
{
    state_ = Waiting;
    program_.clear();
    data_pointer_ = 0;
    current_instruction_ = 0;
    cells_ = vector<uint8_t>(CELL_COUNT, 0);
}


