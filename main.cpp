#include <iostream>
#include <string>
#include "brainfuck.hh"
#include "processor.hh"



using namespace std;

int main()
{
    Brainfuck program;
    string hello = "++++++++++[>+++++ +++++<-]>++++.---.+++++++..+++.>>>+++[>++++++++++<-]>++.<<<<++++++++.--------.+++.----- -.--------.>>++++++++++.";
    program.read_from_string(hello);
    Processor processor;
    processor.load(program);

    while (processor.run(cin, cout))
    {
        continue;
    }

    return 0;
}
