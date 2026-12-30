#include <iostream>
#include "ictest.hh"


using namespace std;


const string INPUT_PROMPT = "Paths to files (empty to stop) > ";

void run_ic_test(vector<string> test_files)
{
    ICTest ictest;
    if(ictest.run(cout, test_files))
    {
        cout << "IC Test success" << endl;
    }
    else
    {
        cout << "IC Test failure" << endl;
    }
}

int main()
{
    vector<string> test_files = {};
    string path = "";

    cout << INPUT_PROMPT;
    while (getline(cin, path))
    {
        if (path == "")
        {
            break;
        }

        test_files.push_back(path);
        cout << "> ";
    }

    run_ic_test(test_files);

    return 0;
}
