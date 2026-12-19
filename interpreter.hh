#ifndef INTERPRETER_HH
#define INTERPRETER_HH

#include "processor.hh"


class Interpreter
{
public:
    Interpreter();
    virtual ~Interpreter();
    void load(Brainfuck program);
    void run(istream& in, ostream& out);
private:
    Processor processor_ = Processor();
};

#endif // INTERPRETER_HH
