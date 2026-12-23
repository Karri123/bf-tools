#ifndef EXECUTIONINFO_HH
#define EXECUTIONINFO_HH


#include <QWidget>
#include "infowidget.hh"


const QString INSTRUCTION_LABEL = "Current instruction";
const QString INSTRUCTION_PTR_LABEL = "Instruction pointer";
const QString DATA_PTR_LABEL = "Data pointer";
const QString STEPS_LABEL = "Operation count";

const QString DATA_PTR_ICON = ":/icons/code.svg";
const QString INSTRUCTION_PTR_ICON = ":/icons/mouse.svg";
const QString INSTRUCTION_ICON = ":/icons/function.svg";
const QString STEPS_ICON = ":/icons/layers.svg";


class ExecutionInfo: public QWidget
{
public:
    ExecutionInfo(QWidget* parent = nullptr);
    virtual ~ExecutionInfo();
    void reset();
    void set_data_ptr(size_t idx);
    void set_instruction_ptr(size_t idx);
    void set_current_instruction(QString instruction);
    void set_steps(size_t count);
private:
    InfoWidget* current_instruction_ = new InfoWidget();
    InfoWidget* data_ptr_ = new InfoWidget();
    InfoWidget* instruction_ptr_ = new InfoWidget();
    InfoWidget* steps_ = new InfoWidget();
};

#endif // EXECUTIONINFO_HH
