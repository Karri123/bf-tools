#ifndef DEBUGGER_HH
#define DEBUGGER_HH


#include "processor.hh"

class Debugger
{
public:
    Debugger();
    virtual ~Debugger();
    size_t get_data_pointer();
    uint8_t get_cell(size_t idx);
    size_t get_current_operation();
    Operation get_operation(size_t idx);
    void write_to_cell(size_t idx, uint8_t);
    void move_data_pointer(size_t count);
    void move_operation_pointer(size_t count);

private:
};

#endif // DEBUGGER_HH
