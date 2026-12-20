#include <iostream>
#include <string>
#include "brainfuck.hh"
#include "interpreter.hh"
#include "compiler.hh"


using namespace std;

int main()
{
    Brainfuck program;
    string hello = "++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.";
    program.read_from_string(hello);
    Interpreter inter;
    inter.load(program);
    inter.run(cin, cout);

    return 0;
}
