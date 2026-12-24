#include "infowidget.hh"

InfoWidget::InfoWidget(QWidget* parent): QWidget(parent)
{
    auto* horizontal = new QHBoxLayout(this);
    auto* vertical = new QVBoxLayout();

    vertical->setContentsMargins(0, 0, 0, 0);
    vertical->setSpacing(6);
    vertical->addWidget(&label_);
    vertical->addWidget(&status_);
    vertical->addStretch();

    horizontal->setContentsMargins(12, 12, 12, 12);
    horizontal->setSpacing(6);
    horizontal->addWidget(&icon_, 0, Qt::AlignTop);
    horizontal->addLayout(vertical);
    horizontal->addStretch();

    QFont font = status_.font();
    font.setPointSize(STATUS_FONT_SIZE);
    status_.setFont(font);

    set_style_sheet(DEFAULT_STYLE_SHEET);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
}

void InfoWidget::set_style_sheet(string style_sheet)
{
    setStyleSheet(QString::fromStdString(style_sheet));
}

InfoWidget::~InfoWidget()
{

}

void InfoWidget::set_status(QString status)
{
    status_.setText(status);
}

void InfoWidget::set_icon(QPixmap pixmap)
{
    icon_.setPixmap(pixmap);
}

void InfoWidget::set_label(QString label)
{
    label_.setText(label);
}