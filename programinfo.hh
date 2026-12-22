#ifndef PROGRAMINFO_HH
#define PROGRAMINFO_HH

#include <string>
#include "labelbox.hh"
#include "processor.hh"
#include "inforow.hh"
#include <QStyle>
#include <map>

using namespace std;

const QString PROGRAM_INFO_TEXT = "Program Info";
const QStyle::StandardPixmap PROGRAM_INFO_ICON = QStyle::SP_MessageBoxInformation;

const map<State, string> STATUS_COLORS = {
    {Idle,     "gray"},
    {Running,  "lime"},
    {Paused,   "orange"},
    {Waiting,  "yellow"},
    {Finished, "lime"},
    {Error,    "red"}
};

const map<State, string> STATUS_TEXT = {
    {Idle,     "Idle"},
    {Running,  "Running"},
    {Paused,   "Paused"},
    {Waiting,  "Waiting"},
    {Finished, "Finished"},
    {Error,    "Error"}
};

const QString COLOR_BRACKETS_BALANCED = "lime";
const QString COLOR_BRACKETS_UNBALANCED = "red";

class ProgramInfo: public QWidget
{
public:
    ProgramInfo(QWidget* parent = nullptr);
    virtual ~ProgramInfo();
    void set_bracket_info(bool balanced);
    void set_status_info(State state);
    void set_instructions(size_t count);
private:
    InfoRow* status_ = new InfoRow();
    InfoRow* brackets_ = new InfoRow();
    InfoRow* instructions_ = new InfoRow();
};

#endif // PROGRAMINFO_HH
