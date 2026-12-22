#ifndef BRAINFUCK_HH
#define BRAINFUCK_HH

#include <string>
#include <vector>
#include <optional>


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

typedef struct Operation
{
    Instruction type;
    size_t idx;
    optional<size_t> matching_bracket;
} Operation;

const string INSTRUCTION_SET = ".,+-<>[]";
constexpr int CELL_COUNT = 30000;

class Brainfuck
{
public:
    Brainfuck();
    virtual ~Brainfuck();
    bool balanced();
    bool read_from_file(string path);
    bool read_from_string(string program);
    bool is_empty();
    vector<Operation> get_program();
    size_t operation_count();
private:
    bool match_brackets();
    bool balanced_ = true;
    bool is_valid(char instruction);
    vector<Operation> program_ = {};
};

#endif // BRAINFUCK_HH
