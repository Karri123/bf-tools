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

    // TESTING COMPILER
    cout << "\n!!TESTING COMPILER!!" << endl;
    Compiler compiler;
    compiler.load(program);
    string path = "";
    cout << "Test output path> ";
    getline(cin, path);
    compiler.compile(path);

    // TESTING INTERPRETER
    cout << "\n!!TESTING INTERPRETER!!" << endl;
    Interpreter interpreter;
    interpreter.load(program);
    interpreter.run(cin, cout);

    return 0;
}
