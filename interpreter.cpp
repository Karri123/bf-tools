#include "interpreter.hh"

Interpreter::Interpreter()
{

}

Interpreter::~Interpreter()
{

}

void Interpreter::load(Brainfuck program)
{
    processor_.load(program);
}

void Interpreter::run(istream& in, ostream& out)
{
    while (processor_.step(in, out) != Finished)
    {
        continue;
    }
}
