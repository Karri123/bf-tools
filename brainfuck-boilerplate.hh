#ifndef BRAINFUCK_BOILERPLATE_HH
#define BRAINFUCK_BOILERPLATE_HH

#include <string>


using namespace std;

const string LOOP_CONDITION = "while (CELLS[DATA_POINTER] != 0)";
const string CELL_INCREMENT = "cell_increment";
const string CELL_DECREMENT = "cell_decrement";
const string MOVE_RIGHT = "move_right";
const string MOVE_LEFT = "move_left";
const string INPUT = "input";
const string OUTPUT = "output";
const string RUNNER_FUNCTION = "void transpiled_program()";
const string MAIN_PROGRAM = R"CODE(
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>

#define CELL_COUNT 30000
uint8_t CELLS[CELL_COUNT];
int DATA_POINTER = 0;

void cell_decrement(size_t n)
{
    CELLS[DATA_POINTER] -= n;
}

void cell_increment(size_t n)
{
    CELLS[DATA_POINTER] += n;
}

void move_left(size_t n)
{
    DATA_POINTER = (DATA_POINTER + CELL_COUNT - n) % CELL_COUNT;
}

void move_right(size_t n)
{
    DATA_POINTER = (DATA_POINTER + n) % CELL_COUNT;
}

void input(size_t n)
{
    for (size_t ii = 0; ii < n; ii++)
    {
        CELLS[DATA_POINTER] = (uint8_t)getchar();
    }
}

void output(size_t n)
{
    for (size_t ii = 0; ii < n; ii++)
    {
        printf("%c", CELLS[DATA_POINTER]);
    }
}

void transpiled_program();
int main()
{
    transpiled_program();
    return 0;
}
)CODE";

#endif // BRAINFUCK_BOILERPLATE_HH
