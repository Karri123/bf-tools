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
    Finished
};

class Processor
{
public:
    Processor();
    virtual ~Processor();
    bool load(Brainfuck program);
    void reset();
    State step(istream& in, ostream& out);
    size_t get_data_pointer() const;
    size_t get_instruction_idx() const;
    optional<Instruction> get_instruction(size_t idx) const;
    uint8_t get_cell(size_t idx) const;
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

    vector<Operation> program_ = {};
    vector<uint8_t> cells_ = {};
    size_t data_pointer_ = 0;
    size_t current_instruction_ = 0;

    State state_ = Waiting;
};

#endif // PROCESSOR_HH
