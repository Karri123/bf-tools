#include "mainwindow.hh"
#include "ui_mainwindow.h"
#include "codeeditor.hh"
#include "infowidget.hh"
#include <QVBoxLayout>
#include <inforow.hh>

#include <QStyle>
#include <QIcon>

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

    InfoWidget* data_ptr_info = new InfoWidget();

    QPixmap test_icon = style()->standardIcon(QStyle::SP_DialogApplyButton).pixmap(20, 20);

    data_ptr_info->set_icon(test_icon);
    data_ptr_info->set_label("Data pointer");
    data_ptr_info->set_status("5");

    layout->addWidget(data_ptr_info);

    InfoRow* test_row = new InfoRow();
    test_row->set_left("Left");
    test_row->set_right("Right");

    layout->addWidget(test_row);

}

MainWindow::~MainWindow()
{
    delete ui;
}
