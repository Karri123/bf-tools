#include "tempfile.hh"
#include <ctime>
#include <filesystem>


Tempfile::Tempfile()
{
    // Not how a temp file should be made but we
    // rock with this
    string timestamp = to_string(time(nullptr));
    filepath_ = TEMP_FILE_FORMAT + timestamp + ".c";
}

Tempfile::~Tempfile()
{
   filesystem::remove(filepath_);
}

string Tempfile::get_filepath()
{
    return filepath_;
}

bool Tempfile::write(shared_ptr<string> data)
{
    file_.open(filepath_);

    if (!file_)
    {
        return false;
    }

    file_ << *data;
    file_.close();

    return true;
}
