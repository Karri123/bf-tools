#include "inputbox.hh"
#include <QVBoxLayout>
#include <QLabel>


InputBox::InputBox(QWidget* parent): QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    QLabel* input_label = new QLabel(INPUT_LABEL);

    layout->addWidget(input_label);
    layout->addWidget(field_);

}

InputBox::~InputBox()
{

}

