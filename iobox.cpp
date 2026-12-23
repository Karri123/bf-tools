#include "iobox.hh"
#include <QStyle>
#include "labelbox.hh"
#include <QHBoxLayout>

IOBox::IOBox(QWidget* parent): QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    LabelBox* box = new LabelBox();
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(box);

    QVBoxLayout* contents = new QVBoxLayout();
    box->set_layout(contents);

    box->set_label(IOBOX_LABEL);
    box->set_icon(QIcon(IOBOX_ICON).pixmap(20, 20));

    output_box_->setReadOnly(true);
    output_box_->setMaximumHeight(150);

    QHBoxLayout* horizontal = new QHBoxLayout();
    contents->addLayout(horizontal);
    horizontal->addWidget(output_box_);
    horizontal->addWidget(input_box_);
}

IOBox::~IOBox()
{

}

void IOBox::set_output(QString text)
{
    output_box_->setPlainText(text);
}
