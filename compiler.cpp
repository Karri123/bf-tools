#include "compiler.hh"
#include <fstream>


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

bool Compiler::write_to_file(string temp_path, shared_ptr<string> program)
{
    ofstream file(temp_path);

    if (!file)
    {
        return false;
    }

    file << program;

    file.close();

    return true;
}
