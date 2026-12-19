#ifndef INTERPRETER_HH
#define INTERPRETER_HH

#include "processor.hh"
#include <memory>

class Interpreter
{
public:
    Interpreter(Brainfuck program);
    virtual ~Interpreter();
    void run(istream& in, ostream& out);
private:
    Processor processor_ = Processor();
};

#endif // INTERPRETER_HH
