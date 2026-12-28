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
    void step();
    void set_program(Brainfuck brainfuck);
    void reset();
    void provide_input(const string& input);
    optional<Operation> get_current_operation();
    string get_output();
    size_t get_data_ptr();
    size_t get_operations();
    size_t get_instruction_ptr();
    uint8_t get_cell(size_t idx);
private:
    stringstream input_;
    ostringstream output_;
    Processor processor_ = Processor();
    std::function<void(State)> update_callback_;
};

#endif // DEBUGGER_HH
