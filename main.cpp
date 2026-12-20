#include "mainwindow.hh"
#include <QApplication>
#include <iostream>
#include <string>
#include "brainfuck.hh"
#include "interpreter.hh"
#include "compiler.hh"


using namespace std;

int main(int argc, char** argv)
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();

    /*
    // these are NOT actual tests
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
    interpreter.run(cin, cout);*/
}
