#ifndef INTERPRETER_HH
#define INTERPRETER_HH

#include "brainfuck.hh"
#include <iostream>
#include <memory>

class Interpreter
{
public:
    Interpreter(Brainfuck program_);
    virtual ~Interpreter();
    void run(istream& in, ostream& out);
private:
    shared_ptr<Brainfuck> program_ = nullptr;
};

#endif // INTERPRETER_HH
