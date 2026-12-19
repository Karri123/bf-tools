#include "tempfile.hh"
#include <ctime>
#include <filesystem>


Tempfile::Tempfile()
{
    // Not how a temp file should be made but we
    // rock with this
    string timestamp = to_string(time(nullptr));
    string filepath_ = TEMP_FILE_FORMAT + timestamp;
    file_.open(filepath_);
}

Tempfile::~Tempfile()
{
    filesystem::remove(filepath_);
}

bool Tempfile::write(string data)
{
    file_.open(filepath_);

    if (!file_)
    {
        return false;
    }

    file_ << data;
    file_.close();

    return true;
}
