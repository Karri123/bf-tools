#include "ictest.hh"
#include <optional>
#include <filesystem>


const string INTERPRETER_NO_OUT = "Error: Interpreter did not output";
const string COMPILER_NO_OUT = "Error: Interpreter did not output";
const string OUTPUT_MISMATCH = "Error: Compiler and interpreter had different outputs";

ICTest::ICTest()
{

}

ICTest::~ICTest()
{

}

optional<string> ICTest::run_compiled()
{
    cout << "hello" << endl;
    char temp[] = "/tmp/bf-test-XXXXXX";

    if (!mkdtemp(temp))
    {
        return nullopt;
    }

    string path = string(temp) + "/program";

    compiler_.load(program_);

    if (!compiler_.compile(path))
    {
        filesystem::remove_all(temp);
        return nullopt;
    }
    cout << "hello2" << endl;

    FILE* pipe = popen(path.c_str(), "r");

    if (!pipe)
    {
        filesystem::remove_all(temp);
        return nullopt;
    }

    string result;
    char buffer[1024];
    size_t count;
    cout << "hello3" << endl;
    while ((count = fread(buffer, 1, sizeof(buffer), pipe)) > 0)
    {
        result.append(buffer, count);
    }
    cout << "hello4" << endl;
    bool read_error = ferror(pipe);
    int status = pclose(pipe);

    filesystem::remove_all(temp);

    if (read_error || status == -1 ||
        !WIFEXITED(status) || WEXITSTATUS(status) != 0)
    {
        return nullopt;
    }

    if (result.empty())
    {
        return nullopt;
    }

    cout << "hello5" << endl;
    return result;
}

optional<string> ICTest::run_interpreted()
{
    interpreter_.load(program_);
    ostringstream out;
    interpreter_.run(cin, out);

    string result = out.str();

    if (result.empty())
    {
        return nullopt;
    }

    return result;
}

bool ICTest::test(ostream& out)
{
    optional<string> compiled_output = run_compiled();
    optional<string> interpreted_output = run_interpreted();
    bool no_errors = true;

    if (!interpreted_output.has_value())
    {
        out << INTERPRETER_NO_OUT << endl;
        no_errors = false;
    }

    if (!compiled_output.has_value())
    {
        out << COMPILER_NO_OUT << endl;
        no_errors = false;
    }

    if (compiled_output != interpreted_output)
    {
        cout << OUTPUT_MISMATCH << endl;
        no_errors = false;
    }

    return no_errors;
}

bool ICTest::run(ostream& out, vector<string> test_files)
{
    bool no_errors = true;
    for (auto& file : test_files)
    {
        program_.read_from_file(file);
        if (!program_.balanced() || program_.is_empty())
        {
            cout << "Invalid program: " << file << endl;
            no_errors = false;
            continue;
        }

        if(!test(out))
        {
            cout << "Error with file: " << file << endl;
            no_errors = false;
        }
    }

    return no_errors;
}
