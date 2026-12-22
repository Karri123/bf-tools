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

    left_panel->addWidget(editor);
    right_panel->addWidget(program_info_);

    connect(editor,
            &CodeEditor::program_updated,
            this,
            &MainWindow::on_program_updated);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_program_updated(const QString& source)
{
    brainfuck_.read_from_string(source.toStdString());
    debugger_.set_program(brainfuck_);

    bool balanced = brainfuck_.balanced();
    size_t operations = brainfuck_.operation_count();
    State state = debugger_.get_state();

    program_info_->set_bracket_info(balanced);
    program_info_->set_status_info(state);
    program_info_->set_instructions(operations);
}
