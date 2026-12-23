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

    QHBoxLayout* controls = new QHBoxLayout();
    right_panel->addLayout(controls);

    button_reset_->setText("Reset");
    button_reset_->setIcon(style()->standardIcon(BUTTON_RESET_ICON).pixmap(20, 20));
    controls->addWidget(button_reset_);

    button_step_->setText("Step");
    button_step_->setIcon(style()->standardIcon(BUTTON_STEP_ICON).pixmap(20, 20));
    controls->addWidget(button_step_);

    button_auto_steps_->setText("Run");
    button_auto_steps_->setIcon(style()->standardIcon(BUTTON_STEP_ICON).pixmap(20, 20));
    controls->addWidget(button_auto_steps_);

    steps_per_sec_->setRange(1, 100);
    steps_per_sec_->setSuffix(" instr/s");
    controls->addWidget(steps_per_sec_);

    timer_->setInterval(steps_per_sec_->value());

    timer_->setInterval(1000 / steps_per_sec_->value());

    connect(steps_per_sec_, &QSpinBox::valueChanged,
            this, [this](int speed)
            {
                timer_->setInterval(1000 / speed);
            });

    connect(timer_, &QTimer::timeout, this, [this]()
            {
                debugger_.step();
            });

    connect(button_reset_, &QPushButton::clicked,
            this, [this]()
            {
                debugger_.reset();
            });

    connect(button_auto_steps_, &QPushButton::clicked,
            this, [this]()
            {
                toggle_run();
            });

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

    connect(io_box_, &IOBox::input_submitted,
            this, [this](const QString& input)
            {
                debugger_.provide_input(input.toStdString());
            if (auto_running_)
            {
                timer_->start();
            }
            });

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::toggle_run()
{
    if (debugger_.get_state() == Finished)
    {
        return;
    }

    auto_running_ = !auto_running_;

    if (auto_running_)
    {
        button_auto_steps_->setText("Pause");
        timer_->start();
    }
    else
    {
        button_auto_steps_->setText("Run");
        timer_->stop();
        program_info_->set_status_info(Paused);
    }
}

void MainWindow::on_debugger_updated(State state)
{
    if (state == Finished)
    {
        auto_running_ = false;
        timer_->stop();
        button_auto_steps_->setText("Run");
    }
    else if (state == Waiting)
    {
        timer_->stop();
    }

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
