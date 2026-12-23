#ifndef IOBOX_H
#define IOBOX_H


#include <QWidget>
#include <QIcon>
#include <QPlainTextEdit>
#include <QLineEdit>


const QString IOBOX_ICON = ":/icons/terminal.svg";
const QString IOBOX_LABEL = "I/O";
const QString INPUT_PLACEHOLDER = "Input (byte)";
const QString OUTPUT_PLACEHOLDER = "Output";

class IOBox: public QWidget
{
    Q_OBJECT
public:
    IOBox(QWidget* parent = nullptr);
    virtual ~IOBox();
    void set_output(QString text);
    QString get_input();
    void reset_input();
signals:
    void input_submitted(const QString& input);
private:
    QPlainTextEdit* output_ = new QPlainTextEdit();
    QLineEdit* input_ = new QLineEdit();
};

#endif // IOBOX_H
