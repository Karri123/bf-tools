#include "brainfuck.hh"
#include <fstream>

Brainfuck::Brainfuck()
{

}

Brainfuck::~Brainfuck()
{

}

bool Brainfuck::is_valid(char instruction)
{
    return INSTRUCTION_SET.find(instruction) != string::npos;
}

bool Brainfuck::read_from_string(string program)
{
    program_ = {};
    for (auto& ch : program)
    {
        if (!is_valid(ch))
        {
            continue;
        }

        program_.push_back(static_cast<Instruction>(ch));
    }

    if (program_.empty())
    {
        return false;
    }

    return true;
}

bool Brainfuck::read_from_file(string path)
{
    ifstream file(path);

    if (!file)
    {
        return false;
    }

    string program = "";
    string line = "";
    while (getline(file, line))
    {
        program += line;
    }

    file.close();

    return read_from_string(program);
}

bool Brainfuck::is_empty()
{
    return program_.empty();
}

vector<Instruction> Brainfuck::get_program()
{
    return program_;
}


