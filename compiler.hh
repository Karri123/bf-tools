#ifndef COMPILER_HH
#define COMPILER_HH

#include <vector>
#include <cstdlib>
#include <memory>
#include "brainfuck.hh"


const string TEMP_FILE_FORMAT = "/tmp/bf-tmp_XXXXXX";

using namespace std;

class Compiler
{
public:
    Compiler();
    virtual ~Compiler();
    void load(Brainfuck program);
    bool compile(string path);
private:
    shared_ptr<string> compile_block(shared_ptr<vector<Instruction>> program);
    shared_ptr<string> attach_boilerplate(shared_ptr<string> program);
    bool write_to_temp(string program);
    bool gcc_compile(string source_path, string destination_path);
    vector<Instruction> program_ = {};
};

#endif // COMPILER_HH
