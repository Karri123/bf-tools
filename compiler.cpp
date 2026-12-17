#include "compiler.hh"


Compiler::Compiler(shared_ptr<Brainfuck> program)
{
    program_ = program;
}

Compiler::~Compiler()
{

}

bool Compiler::compile(string path)
{
    return false;
}
