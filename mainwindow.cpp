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

    LabelBox* program_info = new LabelBox();
    program_info->set_label("Program Info");
    QPixmap info_icon = style()
                            ->standardIcon(QStyle::SP_MessageBoxInformation)
                            .pixmap(20, 20);
    program_info->set_icon(info_icon);

    QVBoxLayout* info_layout = new QVBoxLayout();
    InfoRow* instruction_count = new InfoRow();
    InfoRow* brackets_balanced = new InfoRow();
    instruction_count->set_left("Instructions");
    instruction_count->set_right("0");
    brackets_balanced->set_left("Brackets");
    brackets_balanced->set_right("Balanced");
    info_layout->addWidget(brackets_balanced);
    info_layout->addWidget(instruction_count);
    program_info->set_layout(info_layout);
    brackets_balanced->right_color("lime");

    layout->addLayout(left_panel);
    left_panel->addWidget(editor);
    left_panel->addWidget(program_info);

}

MainWindow::~MainWindow()
{
    delete ui;
}
