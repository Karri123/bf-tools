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

void Processor::loop_start(Operation operation)
{
    if (cells_.at(data_pointer_) != 0)
    {
        return;
    }

    current_operation_ = operation.matching_bracket.value();
}

void Processor::loop_end(Operation operation)
{
    if (cells_.at(data_pointer_) == 0)
    {
        return;
    }

    current_operation_ = operation.matching_bracket.value();
}

void Processor::handle_operation(Operation operation,
                                   istream& in,
                                   ostream& out
                                   )
{
    switch (operation.type)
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
        loop_start(operation);
        break;
    case Instruction::LoopEnd:
        loop_end(operation);
        break;
    default:
        break;
    }
}


State Processor::step(istream& in, ostream& out, bool input_buffered)
{
    if (current_operation_ >= program_.size())
    {
        state_ = Finished;
        return state_;
    }
    operations_++;

    auto& operation = program_.at(current_operation_);

    if (input_buffered &&
        operation.type == Instruction::Input &&
        in.rdbuf()->in_avail() == 0)
    {
        state_ = Waiting;
        return state_;
    }

    handle_operation(program_.at(current_operation_), in, out);
    current_operation_++;

    state_ = current_operation_ >= program_.size()
                 ? Finished
                 : Running;

    return state_;
}

bool Processor::load(Brainfuck program)
{
    program_.clear();
    reset();
    for (auto& operation : program.get_program())
    {
        program_.push_back(operation);
    }

    if (program_.empty())
    {
        return false;
    }

    return true;
}

void Processor::reset()
{
    state_ = Idle;
    operations_ = 0;
    data_pointer_ = 0;
    current_operation_ = 0;
    cells_ = vector<uint8_t>(CELL_COUNT, 0);
}

// Funny little getters
optional<Operation> Processor::get_current_operation()
{
    if (current_operation_ >= program_.size())
    {
        return nullopt;
    }

    return program_.at(current_operation_);
}

size_t Processor::get_operations()
{
    return operations_;
}

size_t Processor::get_instruction_ptr()
{
    return current_operation_;
}

optional<Operation> Processor::get_operation(size_t idx)
{
    if (idx < program_.size())
    {
        return program_.at(idx);
    }

    return optional<Operation>();
}

uint8_t Processor::get_cell(size_t idx)
{
    return cells_.at(idx);
}

size_t Processor::get_data_pointer()
{
    return data_pointer_;
}

State Processor::get_state()
{
    return state_;
}


