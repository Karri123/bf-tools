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

const QString WINDOW_TITLE = "BF Tools";

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_program_updated(const QString& source);

private:
    Ui::MainWindow *ui;
    Compiler compiler_ = Compiler();
    Debugger debugger_ = Debugger();
    Interpreter interpreter_ = Interpreter();
    Brainfuck brainfuck_ = Brainfuck();

    CodeEditor* editor = new CodeEditor();
    ProgramInfo* program_info_ = new ProgramInfo();
};

#endif // MAINWINDOW_HH
