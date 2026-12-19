#include <iostream>
#include <string>
#include "brainfuck.hh"
#include "interpreter.hh"
#include "compiler.hh"



using namespace std;

int main()
{
    Brainfuck program;
    string hello = "++++++++++[>++++++++++<-]>++++.---.+++++++..+++.>>>+++[>++++++++++<-]>++.<<<<++++++++.--------.+++.----- -.--------.>>++++++++++.";
    program.read_from_string(hello);
    Compiler compiler;
    compiler.load(program);
    string path = "";
    cout << "path: ";
    getline(cin, path);
    compiler.compile(path);

    return 0;
}
