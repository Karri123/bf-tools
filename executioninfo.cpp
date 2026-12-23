#include "executioninfo.hh"
#include <string>
#include <QIcon>
#include <QHBoxLayout>

ExecutionInfo::ExecutionInfo(QWidget* parent): QWidget(parent)
{
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    layout->addWidget(current_instruction_);
    layout->addWidget(instruction_ptr_);
    layout->addWidget(data_ptr_);
    layout->addWidget(steps_);

    current_instruction_->set_icon(QIcon(INSTRUCTION_ICON).pixmap(20, 20));
    instruction_ptr_->set_icon(QIcon(INSTRUCTION_PTR_ICON).pixmap(20, 20));
    data_ptr_->set_icon(QIcon(DATA_PTR_ICON).pixmap(20, 20));
    steps_->set_icon(QIcon(STEPS_ICON).pixmap(20, 20));

    current_instruction_->set_label(INSTRUCTION_LABEL);
    instruction_ptr_->set_label(INSTRUCTION_PTR_LABEL);
    data_ptr_->set_label(DATA_PTR_LABEL);
    steps_->set_label(STEPS_LABEL);
    reset();
}


ExecutionInfo::~ExecutionInfo()
{

}

void ExecutionInfo::reset()
{
    data_ptr_->set_status("0");
    instruction_ptr_->set_status("0");
    steps_->set_status("0");
    current_instruction_->set_status("");
}

void ExecutionInfo::set_data_ptr(size_t idx)
{
    data_ptr_->set_status(QString::number(idx));
}

void ExecutionInfo::set_instruction_ptr(size_t idx)
{
    instruction_ptr_->set_status(QString::number(idx));
}

void ExecutionInfo::set_current_instruction(QString instruction)
{
    current_instruction_->set_status(instruction);
}

void ExecutionInfo::set_steps(size_t idx)
{
    steps_->set_status(QString::number(idx));
}