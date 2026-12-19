#ifndef COMPILER_HH
#define COMPILER_HH

#include <vector>
#include <memory>
#include "brainfuck.hh"
#include <string>
#include "brainfuck-boilerplate.hh"


using namespace std;

const string GCC_COMPILE_COMMAND = "gcc -o ";

class Compiler
{
public:
    Compiler();
    virtual ~Compiler();
    void load(Brainfuck program);
    bool compile(string path);
private:
    string get_instruction_template(Instruction type);
    size_t find_matching(size_t idx, shared_ptr<vector<Instruction>> program);
    shared_ptr<string> make_loop(shared_ptr<string> block);
    shared_ptr<string> build_instruction(size_t consecutive, Instruction type);
    size_t count_consecutive(size_t idx, shared_ptr<vector<Instruction>> program);
    pair<size_t, shared_ptr<string>> get_inner(size_t idx,
                                               shared_ptr<vector<Instruction>> program);
    shared_ptr<string> compile_block(   size_t idx,
                                        size_t last,
                                        shared_ptr<vector<Instruction>> program);
    shared_ptr<string> attach_boilerplate(shared_ptr<string> program);
    bool write_to_temp(string program);
    bool gcc_compile(string source_path, string destination_path);
    vector<Instruction> program_ = {};
};

#endif // COMPILER_HH
