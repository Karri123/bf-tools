#ifndef INSTRUCTION_HH
#define INSTRUCTION_HH

enum Instruction_type: char
{
    MoveRight   = '>',
    MoveLeft    = '<',
    Increment   = '+',
    Decrement   = '-',
    Output      = '.',
    Input       = ',',
    LoopStart   = '[',
    LoopEnd     = ']',
    NoInstruction = '#'
};

class Instruction
{
public:
    Instruction(const char instruction);
    ~Instruction();
    Instruction_type get_type();
    bool operator==(Instruction_type& instruction);
    bool operator!=(Instruction_type& instruction);
    bool operator==(Instruction& instruction);
    bool operator!=(Instruction& instruction);
private:
    Instruction_type instruction_ = NoInstruction;
};

#endif // INSTRUCTION_HH
