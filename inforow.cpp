#include "inforow.hh"
#include <QHBoxLayout>

InfoRow::InfoRow(QWidget* parent): QWidget(parent)
{
    auto* box = new QHBoxLayout(this);

    box->setContentsMargins(0, 0, 0, 0);
    box->setSpacing(6);

    box->addWidget(&left_, 0, Qt::AlignLeft);
    box->addStretch();
    box->addWidget(&right_, 0, Qt::AlignRight);
}

InfoRow::~InfoRow()
{

}

void InfoRow::set_left(QString text)
{
    left_.setText(text);
}

void InfoRow::set_right(QString text)
{
    right_.setText(text);
}

void InfoRow::left_color(QString color)
{
    QString color_sheet = "color: ";
    color_sheet += color;
    color_sheet += ";";
    left_.setStyleSheet(color_sheet);
}

void InfoRow::right_color(QString color)
{
    QString color_sheet = "color: ";
    color_sheet += color;
    color_sheet += ";";
    right_.setStyleSheet(color_sheet);
}

