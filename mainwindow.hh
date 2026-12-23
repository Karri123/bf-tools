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


const QString WINDOW_TITLE = "BF Tools";
const QStyle::StandardPixmap BUTTON_STEP_ICON = QStyle::SP_MediaPlay;
const QStyle::StandardPixmap BUTTON_RESET_ICON = QStyle::SP_BrowserReload;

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

    CodeEditor* editor_ = new CodeEditor();
    ProgramInfo* program_info_ = new ProgramInfo();
    QPushButton* button_reset_ = new QPushButton();
    QPushButton* button_step_ = new QPushButton();
    QPushButton* button_auto_steps_ = new QPushButton();
    QSpinBox* steps_per_sec_ = new QSpinBox();

    IOBox* io_box_ = new IOBox();
    bool auto_running_ = false;
    void toggle_run();
    void on_file_updated(const QString& source);
    void on_debugger_updated(State state);
};

#endif // MAINWINDOW_HH
