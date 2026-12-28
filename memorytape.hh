#ifndef MEMORYTAPE_HH
#define MEMORYTAPE_HH


#include <QString>
#include "labelbox.hh"
#include <vector>
#include "memorycell.hh"

using namespace std;

const QString MEMORY_TAPE_TEXT = "Memory Tape";
const QString MEMORY_TAPE_ICON = ":/icons/cassette.svg";


const int CELLS_VISIBLE = 11;

class MemoryTape: public QWidget
{
public:
    MemoryTape(QWidget* parent = nullptr);
    virtual ~MemoryTape();
    void set_cell(size_t cell, uint8_t value);
    void set_data_ptr(size_t ptr);
private:
    void set_cell_numbers();
    QHBoxLayout* cell_row_ = new QHBoxLayout();
    vector<MemoryCell*> cells_ = vector<MemoryCell*>(CELLS_VISIBLE);
    size_t data_ptr_ = 0;
};

#endif // MEMORYTAPE_HH
