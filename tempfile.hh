#ifndef TEMPFILE_HH
#define TEMPFILE_HH


#include <fstream>
#include <string>
#include <memory>


using namespace std;

const std::string TEMP_FILE_FORMAT = "brainfuck_temp_file";

class Tempfile
{
public:
    Tempfile();
    virtual ~Tempfile();
    bool write(shared_ptr<string> data);
    string get_filepath();
private:
    ofstream file_;
    string filepath_;
};

#endif // TEMPFILE_HH
