#include "compiler.hh"
#include <fstream>
#include <cstdlib>


Compiler::Compiler(shared_ptr<Brainfuck> program)
{
    program_ = program;
}

Compiler::~Compiler()
{

}

bool Compiler::compile(string path)
{
    if (!gcc_exists())
    {
        return false;
    }

    return false;
}

bool Compiler::gcc_exists()
{
    if (system("gcc --version") == 0)
    {
        return true;
    }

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
