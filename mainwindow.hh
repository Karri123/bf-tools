#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QString>
#include "compiler.hh"
#include "debugger.hh"
#include "interpreter.hh"
#include "brainfuck.hh"
#include "codeeditor.hh"
#include "programinfo.hh"
#include <QPushButton>
#include <QStyle>
#include "iobox.hh"
#include <QSpinBox>
#include <QTimer>
#include "executioninfo.hh"
#include "memorytape.hh"


const map<Instruction, string> INSTRUCTION_STRING = {
    {MoveRight, ">"},
    {MoveLeft, "<"},
    {Increment, "+"},
    {Decrement, "-"},
    {Output, "."},
    {Input, ","},
    {LoopStart, "["},
    {LoopEnd, "]"}
};

const QString WINDOW_TITLE = "BF Tools";
const QString BUTTON_STEP_ICON = ":/icons/play.svg";
const QString BUTTON_RESET_ICON = ":/icons/undo.svg";
const QString BUTTON_AUTO_ICON = ":/icons/loop.svg";
const QString APP_ICON = ":/icons/brain2.svg";

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    Compiler compiler_ = Compiler();
    Debugger debugger_ = Debugger();
    Interpreter interpreter_ = Interpreter();
    Brainfuck brainfuck_ = Brainfuck();
    QTimer* timer_ = new QTimer();

    ExecutionInfo* execution_info_ = new ExecutionInfo();
    CodeEditor* editor_ = new CodeEditor();
    ProgramInfo* program_info_ = new ProgramInfo();
    QPushButton* button_reset_ = new QPushButton();
    QPushButton* button_step_ = new QPushButton();
    QPushButton* button_auto_steps_ = new QPushButton();
    QSpinBox* steps_per_sec_ = new QSpinBox();
    MemoryTape* memory_tape_ = new MemoryTape();

    IOBox* io_box_ = new IOBox();
    bool auto_running_ = false;
    void toggle_run();
    void on_file_updated(const QString& source);
    void on_debugger_updated(State state);
    void update_memory_tape();
};

#endif // MAINWINDOW_HH
