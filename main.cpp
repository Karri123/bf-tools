#include <iostream>
#include <string>
#include "brainfuck.hh"
#include "interpreter.hh"

using namespace std;

int main()
{
    string hello = "++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.";
    Brainfuck program = Brainfuck(hello);
    Interpreter interpreter(program);
    interpreter.run(cin, cout);
    return 0;
}
