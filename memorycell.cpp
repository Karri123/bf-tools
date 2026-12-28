#include "memorycell.hh"
#include <QVBoxLayout>

MemoryCell::MemoryCell(QWidget* parent): QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->addWidget(value_);
    layout->addWidget(ptr_icon_);
    layout->addWidget(index_);

    value_->setAlignment(Qt::AlignCenter);
    ptr_icon_->setAlignment(Qt::AlignCenter);
    index_->setAlignment(Qt::AlignCenter);

    auto font = value_->font();
    font.setPointSize(VALUE_SIZE);
    value_->setFont(font);

    value_->setText("#");
    index_->setText("#");
}

MemoryCell::~MemoryCell()
{

}

void MemoryCell::set_value(QString value)
{
    value_->setText(value);
}

void MemoryCell::set_index(QString index)
{
    index_->setText(index);
}

void MemoryCell::enable_ptr(bool enabled)
{
    if (!enabled)
    {
        ptr_icon_->setText("");
        return;
    }

    QPixmap pixmap = QIcon(MEMORY_PTR_ICON).pixmap(20, 20);
    ptr_icon_->setPixmap(pixmap);
}