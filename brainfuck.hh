#ifndef BRAINFUCK_HH
#define BRAINFUCK_HH

#include <string>
#include <vector>
#include <cstdint>
#include <iostream>
#include "instruction.hh"

using namespace std;


class Brainfuck
{
public:
    Brainfuck(const string program);
    virtual ~Brainfuck();
    bool run(istream& in, ostream& out);
    void reset();
private:
    void output(ostream& out);
    void input(istream& in);
    void cell_decrement();
    void cell_increment();
    void move_left();
    void move_right();
    void loop_start();
    void loop_end();

    void handle_instruction(Instruction instruction, istream& in, ostream& out);
    bool is_valid(const char instruction);
    vector<Instruction> program_ = {};
    vector<uint8_t> cells_ = {};
    size_t cell_ptr_ = 0;
    size_t program_ptr_ = 0;
};

#endif // BRAINFUCK_HH
