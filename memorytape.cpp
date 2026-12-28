#include "memorytape.hh"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QString>


MemoryTape::MemoryTape(QWidget* parent): QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    auto* box = new LabelBox();
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(box);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);

    box->set_label(MEMORY_TAPE_TEXT);
    box->set_icon(MEMORY_TAPE_ICON);

    auto* contents = new QVBoxLayout();
    box->set_layout(contents);
    contents->addLayout(cell_row_);

    for (size_t ii = 0; ii < CELLS_VISIBLE; ii++)
    {
        auto* cell = new MemoryCell();
        cell->set_index("0");
        cell->set_value("0");
        cells_.at(ii) = cell;
        cell_row_->addWidget(cell);
    }

    set_cell_numbers();
}

MemoryTape::~MemoryTape()
{

}

void MemoryTape::set_data_ptr(size_t ptr)
{
    data_ptr_ = ptr;
    set_cell_numbers();
}

void MemoryTape::set_cell(size_t idx, uint8_t value)
{
    cells_.at(idx)->set_value(QString::number(value));
}

void MemoryTape::set_cell_numbers()
{
    int cell_number = data_ptr_ - CELLS_VISIBLE / 2;
    for (int idx = 0; idx < CELLS_VISIBLE; idx++)
    {
        // epic magic number
        int cell_number_fixed = cell_number % 30000;

        if (cell_number < 0)
        {
            cell_number_fixed = 30000 + cell_number_fixed;
        }

        QString cell_number_text = QString::number(cell_number_fixed);
        cells_.at(idx)->set_index(cell_number_text);
        cells_.at(idx)->enable_ptr(cell_number == data_ptr_);

        cell_number++;
    }
}
