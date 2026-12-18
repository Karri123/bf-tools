#include "processor.hh"


Processor::Processor()
{
    reset();
}

Processor::~Processor()
{

}

bool Processor::load(Brainfuck program)
{
    program_ = program.get_program();
    if (program_.empty())
    {
        return false;
    }

    reset();
    return true;
}

void Processor::reset()
{
    program_.clear();
    data_pointer_ = 0;
    current_instruction_ = 0;
    cells_ = vector<uint8_t>(CELL_COUNT, 0);
}


