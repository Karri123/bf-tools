#include "compiler.hh"
#include "tempfile.hh"
#include <cstdlib>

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

bool Compiler::gcc_compile(string source_path, string destination_path)
{
    string command = GCC_COMPILE_COMMAND;
    command += destination_path;
    command += " ";
    command += source_path;
    return system(command.c_str());
}

bool Compiler::compile(string path)
{
    if (program_.empty())
    {
        return false;
    }


    shared_ptr<string> program = make_shared<string>("hello world");

    Tempfile temp = Tempfile();

    if (!temp.write(program))
    {
        return false;
    }

    if (!gcc_compile(temp.get_filepath(), path))
    {
        return false;
    }

    return true;
}
