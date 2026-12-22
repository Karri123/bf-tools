#ifndef DEBUGGER_HH
#define DEBUGGER_HH


#include "processor.hh"

class Debugger
{
public:
    Debugger();
    virtual ~Debugger();
    State get_state();
    void set_program(Brainfuck brainfuck);
    void reset();
private:
    Processor processor_ = Processor();
};

#endif // DEBUGGER_HH
