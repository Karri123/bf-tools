#include "mainwindow.hh"
#include "ui_mainwindow.h"
#include "codeeditor.hh"

#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle(WINDOW_TITLE);

    QWidget* central = new QWidget(ui->centralwidget);
    QVBoxLayout* layout = new QVBoxLayout(central);
    CodeEditor* editor = new CodeEditor();
    layout->addWidget(editor);
}

MainWindow::~MainWindow()
{
    delete ui;
}
