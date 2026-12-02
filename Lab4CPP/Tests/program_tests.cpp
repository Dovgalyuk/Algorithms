#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <cstdio>

void write_inp(const std::string& text) {
    std::ofstream input("input.txt");
    input << text;
}

std::string read_out() {
    std::ifstream output("output.txt");
    std::string result;
    std::string line;

    while (std::getline(output, line)) {
        result += line + "\n";
    }

    return result;
}

bool run_program(const std::string& program) {
    std::string command = "\"" + program + "\"";
    return std::system(command.c_str()) == 0;
}

void check(const std::string& name, const std::string& actual, const std::string& expected, int& passed, int& failed) {
    if (actual == expected) {
        std::cout << "[PASSED] " << name << '\n';
        passed++;
    } else {
        std::cout << "[FAILED] " << name << '\n';
        std::cout << "Actual:\n" << actual;
        std::cout << "Expected:\n" << expected;
        failed++;
    }
}

void run_test(const std::string& program, const std::string& name, const std::string& input, const std::string& expected, int& passed, int& failed) {
    write_inp(input);

    std::remove("output.txt");

    if (!run_program(program)) {
        std::cout << "Failed " << name << ": program error\n";
        failed++;
        return;
    }

    std::ifstream output("output.txt");

    if (!output.is_open()) {
        std::cout << "Failed " << name << ": output file not found\n";
        failed++;
        return;
    }

    output.close();

    std::string actual = read_out();
    check(name, actual, expected, passed, failed);
}

bool test_task(const std::string& program) {
    int passed = 0;
    int failed = 0;

    {
        std::string input =
            "4 5\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "D 0\n"
            "A B 5\n"
            "A C 3\n"
            "B C 2\n"
            "B D 7\n"
            "C D 4\n"
            "A\n";

        std::string expected =
            "A C 3\n"
            "C B 2\n"
            "C D 4\n";

        run_test(program, "Test 1: simple graph", input, expected, passed, failed);
    }

    {
        std::string input =
            "4 3\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "D 0\n"
            "A B 4\n"
            "B C 2\n"
            "C D 6\n"
            "A\n";

        std::string expected =
            "A B 4\n"
            "B C 2\n"
            "C D 6\n";

        run_test(program, "Test 2: tree graph", input, expected, passed, failed);
    }

    {
        std::string input =
            "3 3\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "A B -5\n"
            "A C 4\n"
            "B C 0\n"
            "A\n";

        std::string expected =
            "A B -5\n"
            "B C 0\n";

        run_test(program, "Test 3: negative weights", input, expected, passed, failed);
    }

    {
        std::string input =
            "1 0\n"
            "A 0\n"
            "A\n";

        std::string expected = "";

        run_test(program, "Test 4: single vertex", input, expected, passed, failed);
    }

    {
        std::string input =
            "4 5\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "D 0\n"
            "A B 5\n"
            "A C 3\n"
            "B C 2\n"
            "B D 7\n"
            "C D 4\n"
            "D\n";

        std::string expected =
            "D C 4\n"
            "C B 2\n"
            "C A 3\n";

        run_test(program, "Test 5: another start", input, expected, passed, failed);
    }

    {
        std::string input =
            "3 3\n"
            "Moscow 0\n"
            "Novgorod 0\n"
            "Pskov 0\n"
            "Moscow Novgorod 5\n"
            "Moscow Pskov 10\n"
            "Novgorod Pskov 3\n"
            "Moscow\n";

        std::string expected =
            "Moscow Novgorod 5\n"
            "Novgorod Pskov 3\n";

        run_test(program, "Test 6: string names", input, expected, passed, failed);
    }

    std::cout << "Tests passed: " << passed << '\n';
    std::cout << "Tests failed: " << failed << '\n';

    return failed == 0;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "Missing required arguments\n";
        return 1;
    }

    if (!test_task(argv[1])) {
        return 1;
    }

    return 0;
}