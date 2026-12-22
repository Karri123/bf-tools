#ifndef PROGRAMINFO_HH
#define PROGRAMINFO_HH

#include <string>
#include "labelbox.hh"
#include <QStyle>

using namespace std;

const QString PROGRAM_INFO_TEXT = "Program Info";
const QStyle::StandardPixmap PROGRAM_INFO_ICON = QStyle::SP_MessageBoxInformation;

class ProgramInfo: public QWidget
{
public:
    ProgramInfo(QWidget* parent = nullptr);
    virtual ~ProgramInfo();
};

#endif // PROGRAMINFO_HH
