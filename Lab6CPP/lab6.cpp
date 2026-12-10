#include "huffman.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

#ifdef _WIN32
int wmain(int argc, wchar_t **argv)
#else
int main(int argc, char **argv)
#endif
{
    if (argc != 4) {
        cerr << "usage: Lab6CPP encode|decode input output\n";
        return 1;
    }

    try {
        filesystem::path mode(argv[1]);
        if (mode != "encode" && mode != "decode") {
            throw runtime_error("wrong mode: use encode or decode");
        }

        filesystem::path input_path(argv[2]);
        filesystem::path output_path(argv[3]);
        ifstream input(input_path, ios::binary);
        if (!input) throw runtime_error("input file failed to open");

        // Check before opening output, since opening it truncates the file.
        if (filesystem::exists(output_path) &&
            filesystem::equivalent(input_path, output_path)) {
            throw runtime_error("input and output must be different files");
        }

        ofstream output(output_path, ios::binary);
        if (!output) throw runtime_error("output file failed to open");

        if (mode == "encode") {
            encode(input, output);
        } else {
            decode(input, output);
        }

        output.close();
        if (!output) throw runtime_error("output file failed to close");
        cout << "Done\n";
    } catch (const exception &error) {
        cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
