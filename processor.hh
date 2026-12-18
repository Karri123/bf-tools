#ifndef PROCESSOR_HH
#define PROCESSOR_HH

#include "brainfuck.hh"
#include <cstdint>

class Processor
{
public:
    Processor();
    virtual ~Processor();
    bool load(Brainfuck program);
    void reset();
    void run();
private:
    vector<Instruction> program_ = {};
    vector<uint8_t> cells_ = {};
    size_t data_pointer_ = 0;
    size_t current_instruction_ = 0;
};

#endif // PROCESSOR_HH
