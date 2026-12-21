#include "labelbox.hh"
#include <QVBoxLayout>
#include <QHBoxLayout>

LabelBox::LabelBox(QWidget* parent): QWidget(parent)
{
    QVBoxLayout* vertical = new QVBoxLayout(this);
    QHBoxLayout* top_bar = new QHBoxLayout();

    top_bar->addWidget(&icon_);
    top_bar->addWidget(&label_);
    top_bar->addStretch();

    vertical->addLayout(top_bar);
    vertical->addWidget(&contents_);
    vertical->addStretch();

    auto font = label_.font();
    font.setPointSize(LABEL_FONT_SIZE);
    label_.setFont(font);
}

LabelBox::~LabelBox()
{

}

void LabelBox::set_label(QString label)
{
    label_.setText(label);
}

void LabelBox::set_icon(QPixmap pixmap)
{
    icon_.setPixmap(pixmap);
}

void LabelBox::set_layout(QLayout* layout)
{
    contents_.setLayout(layout);
}

