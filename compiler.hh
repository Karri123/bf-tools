#ifndef COMPILER_HH
#define COMPILER_HH


#include "brainfuck.hh"
#include <memory>

class Compiler
{
public:
    Compiler(Brainfuck program);
    virtual ~Compiler();
    bool compile(string path);
private:
    string make_program_string(shared_ptr<string> program);
    string build_instruction(Instruction instruction, size_t consecutive);
    bool write_to_file(string temp_path, shared_ptr<string> program);
    bool gcc_exists();
    shared_ptr<Brainfuck> program_ = nullptr;
};

#endif // COMPILER_HH
