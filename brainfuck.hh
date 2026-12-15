#ifndef BRAINFUCK_HH
#define BRAINFUCK_HH

#include <string>
#include <vector>
#include <cstdint>


enum Instruction: char
{
    MoveRight   = '>',
    MoveLeft    = '<',
    Increment   = '+',
    Decrement   = '-',
    Output      = '.',
    Input       = ',',
    LoopStart   = '[',
    LoopEnd     = ']'
};

using namespace std;

class Brainfuck
{
public:
    Brainfuck(const string program);
    ~Brainfuck();
private:
    vector<Instruction> program_ = {};
    vector<uint8_t> cells_ = {};

    bool is_valid(const char instruction);
};

#endif // BRAINFUCK_HH
