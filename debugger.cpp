#include "debugger.hh"


Debugger::Debugger()
{

}

Debugger::~Debugger()
{

}

void Debugger::set_program(Brainfuck brainfuck)
{
    processor_.load(brainfuck);
}

void Debugger::reset()
{
    processor_.reset();
}

State Debugger::get_state()
{
    return processor_.get_state();
}