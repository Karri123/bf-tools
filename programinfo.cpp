#include "programinfo.hh"
#include "inforow.hh"
#include <QVBoxLayout>
#include "processor.hh"

ProgramInfo::ProgramInfo(QWidget* parent): QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    LabelBox* box = new LabelBox();
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(box);

    box->set_label(PROGRAM_INFO_TEXT);
    box->set_icon(style()->standardIcon(PROGRAM_INFO_ICON).pixmap(20, 20));

    QVBoxLayout* contents = new QVBoxLayout();
    box->set_layout(contents);

    status_->set_left("Status");
    status_->set_right(QString::fromStdString(STATUS_TEXT.at(Idle)));
    status_->right_color(QString::fromStdString(STATUS_COLORS.at(Idle)));

    brackets_->set_left("Brackets");
    brackets_->set_right("Balanced");
    brackets_->right_color("lime");

    instructions_->set_left("Instructions");
    instructions_->set_right("0");

    contents->addWidget(status_);
    contents->addWidget(brackets_);
    contents->addWidget(instructions_);
}

ProgramInfo::~ProgramInfo()
{

}

void ProgramInfo::set_bracket_info(bool balanced)
{
    auto color = balanced ? COLOR_BRACKETS_BALANCED : COLOR_BRACKETS_UNBALANCED ;
    QString text  = balanced ? "Balanced" : "Unbalanced" ;
    brackets_->right_color(color);
    brackets_->set_right(text);
}

void ProgramInfo::set_status_info(State state)
{
    auto color = QString::fromStdString(STATUS_COLORS.at(state));
    auto status = QString::fromStdString(STATUS_TEXT.at(state));
    status_->set_right(status);
    status_->right_color(color);
}

void ProgramInfo::set_instructions(size_t count)
{
    QString as_string = QString::number(count);
    instructions_->set_right(as_string);
}


