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

size_t Compiler::find_matching(size_t idx, shared_ptr<vector<Instruction>> program)
{
    int depth = 0;
    size_t matching = idx;
    while (matching < program->size())
    {
        Instruction& instruction = program->at(matching);
        if (instruction == LoopStart)
        {
            depth++;
        }
        else if (instruction == LoopEnd)
        {
            depth--;
        }

        if (depth == 0)
        {
            return matching;
        }

        matching++;
    }

    return idx;
}

string Compiler::get_instruction_template(Instruction type)
{
    switch(type)
    {
    case Input:
        return INPUT;
    case Output:
        return OUTPUT;
    case MoveRight:
        return MOVE_RIGHT;
    case MoveLeft:
        return MOVE_LEFT;
    case Increment:
        return CELL_INCREMENT;
    case Decrement:
        return CELL_DECREMENT;
    default:
        return "";
    }
}

shared_ptr<string> Compiler::make_loop(shared_ptr<string> block)
{
    shared_ptr<string> loop = make_shared<string>(LOOP_CONDITION);
    *loop += "\n{\n";
    *loop += *block;
    *loop += "\n}\n";
    return loop;
}

shared_ptr<string> Compiler::build_instruction(size_t consecutive,
                                               Instruction type)
{
    shared_ptr<string> instruction = make_shared<string>(get_instruction_template(type));
    *instruction += "(";
    *instruction += to_string(consecutive);
    *instruction += ");\n";
    return instruction;
}

pair<size_t, shared_ptr<string>> Compiler::get_inner(size_t idx,
                                           shared_ptr<vector<Instruction>> program)
{
    size_t matching = find_matching(idx, program);
    shared_ptr<string> inner = compile_block(idx + 1, matching - 1, program);
    if (!inner)
    {
        return {idx, nullptr};
    }

    return {matching, make_loop(inner)};
}

size_t Compiler::count_consecutive(size_t idx,
                         shared_ptr<vector<Instruction>> program)
{
    Instruction original = program->at(idx);
    size_t count = 0;
    while (idx < program->size())
    {
        if (program->at(idx) != original)
        {
            return count;
        }

        count++;
        idx++;
    }

    return count;
}

shared_ptr<string> Compiler::compile_block(size_t idx,
                                 size_t last,
                                 shared_ptr<vector<Instruction>> program)
{
    shared_ptr<string> block = make_shared<string>("");
    while (idx <= last)
    {
        Instruction instruction = program->at(idx);

        if (instruction == LoopStart)
        {
            auto inner = get_inner(idx, program);
            *block += *inner.second;
            idx = inner.first;
        }
        else if (instruction != LoopEnd)
        {
            size_t consecutive = count_consecutive(idx, program);
            *block += *build_instruction(consecutive, instruction);
            idx += consecutive - 1;
        }

        idx++;
    }

    return block;
}

bool Compiler::gcc_compile(string source_path, string destination_path)
{
    string command = GCC_COMPILE_COMMAND;
    command += destination_path;
    command += " ";
    command += source_path;
    if (system(command.c_str()) == 0)
    {
        return true;
    }

    return false;
}

shared_ptr<string> Compiler::attach_boilerplate(shared_ptr<string> program)
{
    shared_ptr boilerplate = make_shared<string>(MAIN_PROGRAM);
    *boilerplate += RUNNER_FUNCTION;
    *boilerplate += "\n{\n";
    *boilerplate += *program;
    *boilerplate += "\n}\n";
    return boilerplate;
}

bool Compiler::compile(string path)
{
    if (program_.empty())
    {
        return false;
    }


    shared_ptr<string> compiled = compile_block(0,
                                               program_.size() - 1,
                                               make_shared<vector<Instruction>>(program_)
                                               );

    shared_ptr<string> program = attach_boilerplate(compiled);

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
