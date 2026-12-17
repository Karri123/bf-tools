#ifndef COMPILER_HH
#define COMPILER_HH


#include "brainfuck.hh"
#include <memory>

class Compiler
{
public:
    Compiler(shared_ptr<Brainfuck> program);
    virtual ~Compiler();
    bool compile(string path);
private:
    shared_ptr<Brainfuck> program_ = nullptr;
};

#endif // COMPILER_HH
