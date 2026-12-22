#include "brainfuck.hh"
#include <fstream>
#include <QDebug>
#include <iostream>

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

bool Brainfuck::match_brackets()
{
    // This could be made much faster but
    // it doesn't really matter right now
    for (size_t idx = 0; idx < program_.size(); idx++)
    {
        Operation& operation = program_.at(idx);

        if (operation.type != LoopStart && operation.type != LoopEnd)
        {
            continue;
        }

        if (operation.type == LoopEnd)
        {
            if (!operation.matching_bracket.has_value())
            {
                return false;
            }

            continue;
        }

        int depth = 0;
        size_t matching = idx;

        while (matching < program_.size())
        {
            Operation& match = program_.at(matching);
            if (match.type == LoopStart)
            {
                depth++;
            }
            else if (match.type == LoopEnd)
            {
                depth--;
            }

            if (depth == 0)
            {
                operation.matching_bracket = matching;
                match.matching_bracket = idx;
                break;
            }

            if (depth < 0)
            {
                return false;
            }

            matching++;
        }

        if (depth != 0)
        {
            return false;
        }
    }

    return true;
}

bool Brainfuck::read_from_string(string program)
{
    program_ = {};
    int depth = 0;
    for (size_t idx = 0; idx < program.size(); idx++)
    {
        char ch = program.at(idx);
        if (!is_valid(ch))
        {
            continue;
        }

        Operation operation;
        operation.type = static_cast<Instruction>(ch);
        operation.idx = idx;
        program_.push_back(operation);
    }

    balanced_ = match_brackets();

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

bool Brainfuck::balanced()
{
    return balanced_;
}

bool Brainfuck::is_empty()
{
    return program_.empty();
}

size_t Brainfuck::operation_count()
{
    return program_.size();
}

vector<Operation> Brainfuck::get_program()
{
    return program_;
}


