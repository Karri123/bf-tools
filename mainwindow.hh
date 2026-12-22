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

const QString WINDOW_TITLE = "BF Tools";
const QStyle::StandardPixmap BUTTON_STEP_ICON = QStyle::SP_MediaPlay;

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
    void on_file_updated(const QString& source);

private:
    Ui::MainWindow *ui;
    Compiler compiler_ = Compiler();
    Debugger debugger_ = Debugger();
    Interpreter interpreter_ = Interpreter();
    Brainfuck brainfuck_ = Brainfuck();

    CodeEditor* editor_ = new CodeEditor();
    ProgramInfo* program_info_ = new ProgramInfo();
    QPushButton* button_step_ = new QPushButton();

    void on_debugger_updated(State state);
};

#endif // MAINWINDOW_HH
