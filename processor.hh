#ifndef PROCESSOR_HH
#define PROCESSOR_HH

#include "brainfuck.hh"
#include <cstdint>
#include <optional>
#include <iostream>

enum State
{
    Error,
    Running,
    Waiting,
    Paused,
    Finished,
    Idle
};

class Processor
{
public:
    Processor();
    virtual ~Processor();
    bool load(Brainfuck program);
    void reset();
    State get_state();
    State step(istream& in, ostream& out, bool input_buffered = false);
    size_t get_data_pointer();
    optional<Operation> get_current_operation();
    optional<Operation> get_operation(size_t idx);
    size_t get_instruction_ptr();
    size_t get_operations();
    uint8_t get_cell(size_t idx);
private:
    void handle_operation(Operation operation,
                            istream& in,
                            ostream& out);
    void output(ostream& out);
    void input(istream& in);
    void cell_decrement();
    void cell_increment();
    void move_left();
    void move_right();
    void loop_start(Operation operation);
    void loop_end(Operation operation);

    size_t operations_ = 0;
    vector<Operation> program_ = {};
    vector<uint8_t> cells_ = {};
    size_t data_pointer_ = 0;
    size_t current_operation_ = 0;

    State state_ = Idle;
};

#endif // PROCESSOR_HH
