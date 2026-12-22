#ifndef IOBOX_H
#define IOBOX_H


#include <QWidget>
#include <QIcon>
#include <QPlainTextEdit>

const QString IOBOX_ICON = ":/icons/terminal.svg";
const QString IOBOX_LABEL = "I/O";

class IOBox: public QWidget
{
public:
    IOBox(QWidget* parent = nullptr);
    virtual ~IOBox();
private:
    QPlainTextEdit* output_box_ = new QPlainTextEdit();
};

#endif // IOBOX_H
