#ifndef TEMPFILE_HH
#define TEMPFILE_HH


#include <fstream>
#include <string>


using namespace std;

const std::string TEMP_FILE_FORMAT = "brainfuck_temp_file";

class Tempfile
{
public:
    Tempfile();
    virtual ~Tempfile();
    bool write(string data);
private:
    ofstream file_;
    string filepath_;
};

#endif // TEMPFILE_HH
