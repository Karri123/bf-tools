#ifndef LABELBOX_HH
#define LABELBOX_HH

#include <QWidget>
#include <QLabel>
#include <QPixmap>
#include <QLayout>


constexpr int LABEL_FONT_SIZE = 14;

class LabelBox: public QWidget
{
public:
    LabelBox(QWidget* parent = nullptr);
    virtual ~LabelBox();
    void set_label(QString label);
    void set_icon(QPixmap pixmap);
    void set_layout(QLayout* layout);
private:
    QLabel label_ = QLabel();
    QLabel icon_ = QLabel();
    QWidget contents_ = QWidget();
};

#endif // LABELBOX_HH
