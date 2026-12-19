#include "compiler.hh"


Compiler::Compiler()
{

}

Compiler::~Compiler()
{

}

void Compiler::load(Brainfuck program)
{
    program_ = program.get_program();
}

bool Compiler::compile(string path)
{
    if (program_.empty())
    {
        return false;
    }

    shared_ptr<string> compiled = compile_block(make_shared<vector<Instruction>>(program_));
    if (!compiled)
    {
        return false;
    }

    shared_ptr<string> program = attach_boilerplate(compiled);
    if (!program)
    {
        return false;
    }

    return true;
}
