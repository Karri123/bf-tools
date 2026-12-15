#include <iostream>
#include <string>
#include <brainfuck.hh>

using namespace std;

int main()
{
    string hello = "++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.";
    Brainfuck program = Brainfuck(hello);
    program.run(cin, cout);
    return 0;
}
