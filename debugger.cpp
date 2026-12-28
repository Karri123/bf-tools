#include "debugger.hh"
#include <utility>

Debugger::Debugger()
{

}

Debugger::~Debugger()
{

}

void Debugger::set_update_callback(std::function<void(State)> callback)
{
    update_callback_ = std::move(callback);
}

void Debugger::step()
{
    State state = processor_.step(input_, output_, true);

    if (update_callback_)
    {
        update_callback_(state);
    }
}

uint8_t Debugger::get_cell(size_t idx)
{
    return processor_.get_cell(idx);
}

string Debugger::get_output()
{
    return output_.str();
}

void Debugger::provide_input(const string& input)
{
    input_ << input;
}

void Debugger::set_program(Brainfuck brainfuck)
{
    processor_.load(brainfuck);
}

void Debugger::reset()
{
    output_.str("");
    output_.clear();
    input_.str("");
    input_.clear();
    processor_.reset();
    update_callback_(processor_.get_state());
}

size_t Debugger::get_data_ptr()
{
    return processor_.get_data_pointer();
}

size_t Debugger::get_operations()
{
    return processor_.get_operations();
}

State Debugger::get_state()
{
    return processor_.get_state();
}

size_t Debugger::get_instruction_ptr()
{
    return processor_.get_instruction_ptr();
}

optional<Operation> Debugger::get_current_operation()
{
    return processor_.get_current_operation();
}