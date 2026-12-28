#include "mainwindow.hh"
#include "ui_mainwindow.h"
#include "codeeditor.hh"
#include <QVBoxLayout>
#include "programinfo.hh"
#include <QStyle>
#include <QIcon>
#include <string>


using namespace std;

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle(WINDOW_TITLE);
    resize(1280, 720);
    setMinimumSize(1280, 720);
    this->setWindowIcon(QIcon(APP_ICON));

    QHBoxLayout* layout = new QHBoxLayout(ui->centralwidget);
    QVBoxLayout* left_panel = new QVBoxLayout();
    QVBoxLayout* right_panel = new QVBoxLayout();
    layout->addLayout(left_panel, 2);
    layout->addLayout(right_panel, 3);

    left_panel->addWidget(editor_);
    QHBoxLayout* left_bottom = new QHBoxLayout();
    left_bottom->addWidget(io_box_);
    left_bottom->addWidget(program_info_);
    left_panel->addLayout(left_bottom);

    right_panel->addWidget(memory_tape_);

    QHBoxLayout* controls = new QHBoxLayout();
    right_panel->addWidget(execution_info_);
    right_panel->addLayout(controls);


    button_reset_->setText("Reset");
    button_reset_->setIcon(QIcon(BUTTON_RESET_ICON).pixmap(20, 20));
    controls->addWidget(button_reset_);

    button_step_->setText("Step");
    button_step_->setIcon(QIcon(BUTTON_STEP_ICON).pixmap(20, 20));
    controls->addWidget(button_step_);

    button_auto_steps_->setText("Run");
    button_auto_steps_->setIcon(QIcon(BUTTON_AUTO_ICON).pixmap(20, 20));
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
                execution_info_->reset();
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

void MainWindow::update_memory_tape()
{
    size_t data_ptr = debugger_.get_data_ptr();
    memory_tape_->set_data_ptr(data_ptr);

    int cell_number = data_ptr - CELLS_VISIBLE / 2;
    for (size_t ii = 0; ii < CELLS_VISIBLE; ii++)
    {
        // copy pasted magic number logic HEHEHEHEHE
        int cell_number_fixed = cell_number % 30000;
        if (cell_number < 0)
        {
            cell_number_fixed = 30000 + cell_number_fixed;
        }

        uint8_t value = debugger_.get_cell(cell_number_fixed);
        memory_tape_->set_cell(ii, value);
    }
}

void MainWindow::on_debugger_updated(State state)
{
    editor_->setReadOnly(state != Idle);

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

    update_memory_tape();

    program_info_->set_status_info(state);
    optional<Operation> operation = debugger_.get_current_operation();

    size_t data_ptr = debugger_.get_data_ptr();
    size_t instruction_ptr = debugger_.get_instruction_ptr();
    size_t operations = debugger_.get_operations();

    execution_info_->set_data_ptr(data_ptr);
    execution_info_->set_steps(operations);
    execution_info_->set_instruction_ptr(instruction_ptr);

    if (operation.has_value())
    {
        // I love how ugly this is
        string instruction = INSTRUCTION_STRING.at(operation.value().type);
        execution_info_->set_current_instruction(QString::fromStdString(instruction));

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
