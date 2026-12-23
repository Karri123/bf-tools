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

void Debugger::step(bool input_submitted)
{
    State state = processor_.step(input_, output_, input_submitted);
    if (state == Finished || state == Waiting)
    {
        return;
    }

    if (update_callback_)
    {
        update_callback_(state);
    }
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
    processor_.reset();
    update_callback_(processor_.get_state());
}

State Debugger::get_state()
{
    return processor_.get_state();
}

optional<Operation> Debugger::get_current_operation()
{
    return processor_.get_current_operation();
}