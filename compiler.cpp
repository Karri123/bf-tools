#include "compiler.hh"
#include <fstream>
#include <cstdlib>


Compiler::Compiler(Brainfuck program)
{
    program_ = make_shared<Brainfuck>(program);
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
    // Does not check if the version if 0
    // but if the command was ran at all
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
