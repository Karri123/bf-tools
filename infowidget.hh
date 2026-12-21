#ifndef INFOWIDGET_HH
#define INFOWIDGET_HH


#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPixmap>
#include <QLabel>
#include <QString>


using namespace std;

constexpr int STATUS_FONT_SIZE = 18;
const string DEFAULT_STYLE_SHEET = R"CODE(
background-color: #090b21;
border-radius: 8px;
color: white;
)CODE";

class InfoWidget: public QWidget
{
public:
    InfoWidget(QWidget* parent = nullptr);
    ~InfoWidget();
    void set_status(QString status);
    void set_icon(QPixmap pixmap);
    void set_label(QString label);
    void set_style_sheet(string style_sheet);
private:
    QLabel label_ = QLabel();
    QLabel status_ = QLabel();
    QLabel icon_ = QLabel();
};

#endif // INFOWIDGET_HH
