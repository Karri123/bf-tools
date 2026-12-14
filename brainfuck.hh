#ifndef BRAINFUCK_HH
#define BRAINFUCK_HH

#include <string>
#include <vector>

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
    bool validate();
    vector<Instruction> program_ = {};
};

#endif // BRAINFUCK_HH
