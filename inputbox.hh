#ifndef INPUTBOX_HH
#define INPUTBOX_HH

#include <QWidget>
#include <QLineEdit>
#include <QString>


const QString INPUT_LABEL = "Input (byte)";

class InputBox: public QWidget
{
public:
    InputBox(QWidget* parent = nullptr);
    virtual ~InputBox();
private:
    QLineEdit* field_ = new QLineEdit();
};

#endif // INPUTBOX_HH
