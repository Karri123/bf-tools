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

    output_->setReadOnly(true);
    output_->setMaximumHeight(150);
    output_->setPlaceholderText(OUTPUT_PLACEHOLDER);

    input_->setPlaceholderText(INPUT_PLACEHOLDER);

    QHBoxLayout* horizontal = new QHBoxLayout();
    contents->addLayout(horizontal);

    horizontal->addWidget(output_);
    horizontal->addWidget(input_);

    connect(input_, &QLineEdit::returnPressed,
            this, [this]()
            {
                emit input_submitted(input_->text());
                reset_input();
            });
}

IOBox::~IOBox()
{

}

void IOBox::set_output(QString text)
{
    output_->setPlainText(text);
}

void IOBox::reset_input()
{
    input_->clear();
    input_->setPlaceholderText(INPUT_PLACEHOLDER);
}

QString IOBox::get_input()
{
    return input_->text();
}
