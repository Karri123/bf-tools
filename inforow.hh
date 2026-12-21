#ifndef INFOROW_HH
#define INFOROW_HH


#include <QWidget>
#include <QLabel>


using namespace std;

class InfoRow: public QWidget
{
public:
    InfoRow(QWidget* parent = nullptr);
    virtual ~InfoRow();
    void left_color(QString color);
    void right_color(QString color);
    void set_left(QString text);
    void set_right(QString text);
private:
    QLabel left_ = QLabel();
    QLabel right_ = QLabel();
};

#endif // INFOROW_HH
