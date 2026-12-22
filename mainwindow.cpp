#include "mainwindow.hh"
#include "ui_mainwindow.h"
#include "codeeditor.hh"
#include <QVBoxLayout>
#include "programinfo.hh"

#include <QStyle>
#include <QIcon>

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle(WINDOW_TITLE);
    resize(1280, 720);
    setMinimumSize(1280, 720);

    QHBoxLayout* layout = new QHBoxLayout(ui->centralwidget);
    QVBoxLayout* left_panel = new QVBoxLayout();
    QVBoxLayout* right_panel = new QVBoxLayout();
    layout->addLayout(left_panel);
    layout->addLayout(right_panel);

    left_panel->addWidget(editor_);
    left_panel->addWidget(io_box_);
    right_panel->addWidget(program_info_);

    button_step_->setText("Step");
    button_step_->setIcon(style()->standardIcon(BUTTON_STEP_ICON).pixmap(20, 20));
    right_panel->addWidget(button_step_);

    connect(button_step_, &QPushButton::clicked,
            this, [this]()
            {
                debugger_.step();
            });

    connect(editor_,
            &CodeEditor::file_updated,
            this,
            &MainWindow::on_file_updated);

    debugger_.set_update_callback([this](State state)
                                  {
                                      on_debugger_updated(state);
                                  });

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_debugger_updated(State state)
{
    program_info_->set_status_info(state);
    optional<Operation> operation = debugger_.get_current_operation();

    if (operation.has_value())
    {
        editor_->highlight_instruction(operation->idx);
    }

    io_box_->set_output(QString::fromStdString(debugger_.get_output()));
}

void MainWindow::on_file_updated(const QString& source)
{
    brainfuck_.read_from_string(source.toStdString());
    debugger_.reset();
    debugger_.set_program(brainfuck_);

    bool balanced = brainfuck_.balanced();
    size_t operations = brainfuck_.operation_count();
    State state = debugger_.get_state();

    program_info_->set_bracket_info(balanced);
    program_info_->set_status_info(state);
    program_info_->set_instructions(operations);
}
