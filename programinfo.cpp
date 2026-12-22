#include "programinfo.hh"
#include "inforow.hh"
#include <QVBoxLayout>

ProgramInfo::ProgramInfo(QWidget* parent): QWidget(parent)
{
    LabelBox* box = new LabelBox(this);
    box->set_label(PROGRAM_INFO_TEXT);
    box->set_icon(style()->standardIcon(PROGRAM_INFO_ICON).pixmap(20, 20));

    QVBoxLayout* contents = new QVBoxLayout();
    box->set_layout(contents);

    InfoRow* brackets = new InfoRow();
    brackets->set_left("Brackets");
    brackets->set_right("Balanced");
    brackets->right_color("lime");

    InfoRow* instructions = new InfoRow();
    brackets->set_left("Instructions");
    brackets->set_right("0");

    InfoRow* status = new InfoRow();
    status->set_left("Status");
    status->set_right("Stopped");
    status->right_color("lime");

    contents->addWidget(brackets);
    contents->addWidget(instructions);
    contents->addWidget(status);
}

ProgramInfo::~ProgramInfo()
{

}


