#include "interpreter.hh"

Interpreter::Interpreter(Brainfuck program)
{
    processor_.load(program);
}

Interpreter::~Interpreter()
{

}

void Interpreter::run(istream& in, ostream& out)
{
    while (processor_.run(in, out))
    {
        continue;
    }
}
