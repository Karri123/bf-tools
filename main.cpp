#include <iostream>
#include <string>
#include "brainfuck.hh"
#include "interpreter.hh"



using namespace std;

int main()
{
    Brainfuck program;
    string hello = "++++++++++[>+++++ +++++<-]>++++.---.+++++++..+++.>>>+++[>++++++++++<-]>++.<<<<++++++++.--------.+++.----- -.--------.>>++++++++++.";
    program.read_from_string(hello);
    Interpreter interpreter;
    interpreter.load(program);
    interpreter.run(cin, cout);

    return 0;
}
