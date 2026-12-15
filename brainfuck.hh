#ifndef BRAINFUCK_HH
#define BRAINFUCK_HH

#include <string>
#include <vector>
#include <cstdint>
#include <iostream>


enum Instruction: char
{
    MoveRight   = '>',
    MoveLeft    = '<',
    Increment   = '+',
    Decrement   = '-',
    Output      = '.',
    Input       = ',',
    LoopStart   = '[',
    LoopEnd     = ']',
};

using namespace std;

class Brainfuck
{
public:
    Brainfuck(const string program);
    ~Brainfuck();
protected:
    void output(ostream &out);
    void cell_decrement();
    void cell_increment();
    bool program_decrement();
    bool program_increment();
    Instruction get_instruction();

private:
    vector<Instruction> program_ = {};
    vector<uint8_t> cells_ = {};
    size_t cell_ptr_ = 0;
    size_t program_ptr_ = 0;

    bool is_valid(const char instruction);
};

#endif // BRAINFUCK_HH
