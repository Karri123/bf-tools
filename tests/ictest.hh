/*
 * Testing if compiled and interpreted
 * results are the same
 */

#ifndef ICTEST_HH
#define ICTEST_HH

#include "../compiler.hh"
#include "../interpreter.hh"
#include "../brainfuck.hh"


class ICTest
{
public:
    ICTest();
    virtual ~ICTest();
    bool run(ostream& out, vector<string> test_files);
private:
    bool test(ostream& out);
    optional<string> run_compiled();
    optional<string> run_interpreted();

    Brainfuck program_ = Brainfuck();
    Compiler compiler_ = Compiler();
    Interpreter interpreter_ = Interpreter();
};

#endif // ICTEST_HH
