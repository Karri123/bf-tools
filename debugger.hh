#ifndef DEBUGGER_HH
#define DEBUGGER_HH


#include "processor.hh"
#include <functional>
#include <sstream>

using namespace std;

class Debugger
{
public:
    Debugger();
    virtual ~Debugger();
    State get_state();
    void set_update_callback(std::function<void(State)> callback);
    void step(bool input_submitted = false);
    void set_program(Brainfuck brainfuck);
    void reset();
    void provide_input(const string& input);
    optional<Operation> get_current_operation();
    string get_output();
private:
    stringstream input_;
    ostringstream output_;
    Processor processor_ = Processor();
    std::function<void(State)> update_callback_;
};

#endif // DEBUGGER_HH
