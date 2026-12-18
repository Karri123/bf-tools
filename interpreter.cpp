#include "interpreter.hh"

Interpreter::Interpreter(Brainfuck program)
{
    program_ = make_shared<Brainfuck>(program);
}

Interpreter::~Interpreter()
{

}

void Interpreter::run(istream& in, ostream& out)
{
    while (program_->run(in, out))
    {
        continue;
    }
}
