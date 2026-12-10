#include "huffman.h"
#include <iostream>
#include <sstream>
#include <random>
#include <stdexcept>

using namespace std;

string pack(const string &data)
{
    istringstream input(data);
    ostringstream output;
    encode(input, output);
    return output.str();
}

void round_trip(const string &data)
{
    istringstream input(pack(data));
    ostringstream output;
    decode(input, output);
    if (output.str() != data) throw runtime_error("round trip failed");
}

void reject(const string &archive)
{
    istringstream input(archive);
    ostringstream output;
    try { decode(input, output); }
    catch (const runtime_error &) { return; }
    throw runtime_error("invalid archive was accepted");
}

int main()
{
    try {
        round_trip("");
        round_trip("a");
        round_trip(string(10000, 'a'));
        round_trip(string(1000, '\0'));
        round_trip("hello world\nspaces and\ttabs\r\n");
        string bytes;
        for (int i = 0; i < 256; i++) bytes += static_cast<char>(i);
        round_trip(bytes);

        mt19937 random(53);
        for (int test = 0; test < 100; test++) {
            string data;
            size_t size = random() % 5000;
            for (size_t i = 0; i < size; i++) {
                data += static_cast<char>(random() % 256);
            }
            round_trip(data);
        }

        // Handwritten archive: size 1, leaf 'a', code 0, then padding.
        string single = "HUF1";
        single += char(1);
        single.append(7, '\0');
        single += char(0xB0);
        single += char(0x80);
        if (pack("a") != single) throw runtime_error("wrong archive format");
        istringstream known(single);
        ostringstream restored;
        decode(known, restored);
        if (restored.str() != "a") throw runtime_error("known archive failed");

        string archive = pack(bytes);
        for (size_t i = 0; i < archive.size(); i++) reject(archive.substr(0, i));
        archive[0] = 'X';
        reject(archive);
        single[13] = char(0xC0); // Single-symbol code must be zero.
        reject(single);
        string bad_tree = "HUF1";
        bad_tree += char(1);
        bad_tree.append(7, '\0');
        bad_tree.append(100, '\0'); // Too many nested internal nodes.
        reject(bad_tree);

        ostringstream failed;
        failed.setstate(ios::badbit);
        istringstream source("abc");
        bool caught = false;
        try { encode(source, failed); }
        catch (const runtime_error &) { caught = true; }
        if (!caught) throw runtime_error("output error was ignored");

        cout << "All Huffman tests passed\n";
    } catch (const exception &error) {
        cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
