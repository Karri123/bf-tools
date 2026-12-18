#ifndef BRAINFUCK_HH
#define BRAINFUCK_HH

#include <string>
#include <vector>


using namespace std;

enum Instruction: char
{
    Input = ',',
    Output = '.',
    MoveRight = '>',
    MoveLeft = '<',
    Increment = '+',
    Decrement = '-',
    LoopStart = '[',
    LoopEnd = ']'
};

const string INSTRUCTION_SET = ".,+-<>[]";
constexpr int CELL_COUNT = 30000;

class Brainfuck
{
public:
    Brainfuck();
    virtual ~Brainfuck();
    bool read_from_file(string path);
    bool read_from_string(string program);
    bool is_empty();
    vector<Instruction> get_program();
private:
    bool is_valid(char instruction);
    vector<Instruction> program_ = {};
};

#endif // BRAINFUCK_HH
