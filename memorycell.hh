#ifndef MEMORYCELL_HH
#define MEMORYCELL_HH

#include <QWidget>
#include <QLabel>

const QString MEMORY_PTR_ICON = ":/icons/arrow_up.svg";
const int VALUE_SIZE = 20;


class MemoryCell: public QWidget
{
public:
    MemoryCell(QWidget* parent = nullptr);
    virtual ~MemoryCell();
    void set_value(QString value);
    void set_index(QString index);
    void enable_ptr(bool enabled);
private:
    QLabel* value_ = new QLabel();
    QLabel* index_ = new QLabel();
    QLabel* ptr_icon_ = new QLabel();
};

#endif // MEMORYCELL_HH
