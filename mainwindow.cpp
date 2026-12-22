#include "mainwindow.hh"
#include "ui_mainwindow.h"
#include "codeeditor.hh"
#include "infowidget.hh"
#include <QVBoxLayout>
#include "inforow.hh"
#include "labelbox.hh"

#include <QStyle>
#include <QIcon>

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle(WINDOW_TITLE);

    QHBoxLayout* layout = new QHBoxLayout(ui->centralwidget);
    QVBoxLayout* left_panel = new QVBoxLayout();
    CodeEditor* editor = new CodeEditor();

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
    bool valid = brainfuck_.read_from_string(source.toStdString());
}
