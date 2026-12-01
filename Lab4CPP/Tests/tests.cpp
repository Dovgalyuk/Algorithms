#include <iostream>
#include <fstream>
#include <string>

int FAILED_TESTS = 0;

void write_inp(std::string &text) {
    std::ofstream input("input.txt");
    input << text;
    input.close();
}

std::string read_out() {
    std::ifstream output("output.txt");

    std::string result;
    std::string line;

    while (std::getline(output, line)) {
        result += line;
        result += "\n";
    }

    return result;
}

void clear_out() {
    std::ofstream output("output.txt", std::ios::trunc);
}

bool run_program(std::string &program) {
    std::string command = "\"" + program + "\"";
    return std::system(command.c_str()) == 0;
}

void check(std::string &name, std::string &actual, std::string &expected) {
    if (actual == expected) {
        std::cout << "[PASSED] : " << name << "\n";
    } else {
        std::cout << "[FAILED] : " << name << "\n";
        std::cout << actual << " != " << expected << "\n";
        FAILED_TESTS++;
    }
}

void test_kruskal(std::string &program) {
    {
        clear_out();

        std::string test =
            "4 5\n"
            "A 10\n"
            "B 20\n"
            "C 30\n"
            "D 40\n"
            "A B 5\n"
            "A C 2\n"
            "B C 3\n"
            "B D 6\n"
            "C D 4\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp =
                "A C 2\n"
                "B C 3\n"
                "C D 4\n"
                "9\n";

            std::string actual = read_out();
            std::string name = "Kruskal: basic test";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "2 1\n"
            "A 0\n"
            "B 0\n"
            "A B 5\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp =
                "A B 5\n"
                "5\n";

            std::string actual = read_out();
            std::string name = "Kruskal: one edge";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "1 0\n"
            "A 10\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp = "0\n";

            std::string actual = read_out();
            std::string name = "Kruskal: one vertex";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "3 3\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "A B 1\n"
            "B C 2\n"
            "A C 10\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp =
                "A B 1\n"
                "B C 2\n"
                "3\n";

            std::string actual = read_out();
            std::string name = "Kruskal: cycle";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "4 6\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "D 0\n"
            "A B 1\n"
            "B C 2\n"
            "A C 3\n"
            "C D 4\n"
            "A D 10\n"
            "B D 15\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp =
                "A B 1\n"
                "B C 2\n"
                "C D 4\n"
                "7\n";

            std::string actual = read_out();
            std::string name = "Kruskal: cycle rejection";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "3 3\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "A B -5\n"
            "B C 2\n"
            "A C 4\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp =
                "A B -5\n"
                "B C 2\n"
                "-3\n";

            std::string actual = read_out();
            std::string name = "Kruskal: negative weights";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "3 5\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "A A -100\n"
            "A B 10\n"
            "B A 2\n"
            "B C 3\n"
            "A C 8\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp =
                "B C 3\n"
                "B A 2\n"
                "5\n";

            std::string actual = read_out();
            std::string name = "Kruskal: loops and opposite edges";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "4 2\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "D 0\n"
            "A B 3\n"
            "C D 5\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp = "-1\n";

            std::string actual = read_out();
            std::string name = "Kruskal: disconnected graph";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test = "0 0\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp = "-1\n";

            std::string actual = read_out();
            std::string name = "Kruskal: empty graph";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "2 1\n"
            "A 0\n"
            "B 0\n"
            "A C 5\n";

        write_inp(test);

        if (run_program(program)) {
            std::cout << "[FAILED] Kruskal: invalid vertex\n";
            FAILED_TESTS++;
        } else {
            std::string exp = "";

            std::string actual = read_out();
            std::string name = "Kruskal: invalid vertex";

            check(name, actual, exp);
        }
    }

        {
        clear_out();

        std::string test =
            "3 3\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "A B -10\n"
            "B C -5\n"
            "A C -1\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp =
                "A B -10\n"
                "B C -5\n"
                "-15\n";

            std::string actual = read_out();
            std::string name = "Kruskal: all negative weights";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "3 3\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "A B 0\n"
            "B C 0\n"
            "A C 10\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp =
                "A B 0\n"
                "B C 0\n"
                "0\n";

            std::string actual = read_out();
            std::string name = "Kruskal: zero weights";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "4 3\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "D 0\n"
            "A B 5\n"
            "B C 5\n"
            "C D 5\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp =
                "A B 5\n"
                "B C 5\n"
                "C D 5\n"
                "15\n";

            std::string actual = read_out();
            std::string name = "Kruskal: equal weights";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "6 5\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "D 0\n"
            "E 0\n"
            "F 0\n"
            "A B 5\n"
            "B C 4\n"
            "C D 3\n"
            "D E 2\n"
            "E F 1\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp =
                "A B 5\n"
                "B C 4\n"
                "C D 3\n"
                "D E 2\n"
                "E F 1\n"
                "15\n";

            std::string actual = read_out();
            std::string name = "Kruskal: chain";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "5 4\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "D 0\n"
            "E 0\n"
            "A B 1\n"
            "A C 2\n"
            "A D 3\n"
            "A E 4\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp =
                "A E 4\n"
                "A D 3\n"
                "A C 2\n"
                "A B 1\n"
                "10\n";

            std::string actual = read_out();
            std::string name = "Kruskal: star";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "4 3\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "D 0\n"
            "A B 1\n"
            "B C 2\n"
            "A C 3\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp = "-1\n";
            std::string actual = read_out();
            std::string name = "Kruskal: isolated vertex";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "3 0\n"
            "A 0\n"
            "B 0\n"
            "C 0\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp = "-1\n";
            std::string actual = read_out();
            std::string name = "Kruskal: no edges";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "3 3\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "A A 1\n"
            "B B 2\n"
            "C C 3\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp = "-1\n";
            std::string actual = read_out();
            std::string name = "Kruskal: only loops";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "3 3\n"
            "Novgorod 10\n"
            "Moscow 20\n"
            "Petersburg 30\n"
            "Novgorod Moscow 4\n"
            "Moscow Petersburg 6\n"
            "Novgorod Petersburg 15\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp =
                "Novgorod Moscow 4\n"
                "Moscow Petersburg 6\n"
                "10\n";

            std::string actual = read_out();
            std::string name = "Kruskal: string names";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "3 2\n"
            "A 0\n"
            "B 0\n"
            "C 0\n"
            "A B 2000000000\n"
            "B C 2000000000\n";

        write_inp(test);

        if (!run_program(program)) {
            std::cout << "[FAILED] Kruskal: program error\n";
            FAILED_TESTS++;
        } else {
            std::string exp =
                "A B 2000000000\n"
                "B C 2000000000\n"
                "4000000000\n";

            std::string actual = read_out();
            std::string name = "Kruskal: large weights";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "2 0\n"
            "A 10\n"
            "A 20\n";

        write_inp(test);

        if (run_program(program)) {
            std::cout << "[FAILED] Kruskal: duplicate vertex\n";
            FAILED_TESTS++;
        } else {
            std::string exp = "";
            std::string actual = read_out();
            std::string name = "Kruskal: duplicate vertex";

            check(name, actual, exp);
        }
    }

    {
        clear_out();

        std::string test =
            "2 2\n"
            "A 0\n"
            "B 0\n"
            "A B 1\n"
            "A B 5\n";

        write_inp(test);

        if (run_program(program)) {
            std::cout << "[FAILED] Kruskal: duplicate edge\n";
            FAILED_TESTS++;
        } else {
            std::string exp = "";
            std::string actual = read_out();
            std::string name = "Kruskal: duplicate edge";

            check(name, actual, exp);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cout << "Lab4CPP executable not specified\n";
        return 1;
    }

    std::string program = argv[1];

    test_kruskal(program);

    std::cout << '\n';

    if (FAILED_TESTS == 0) {
        std::cout << "All tests passed!! Time for matcha latte with a coconut milk\n";
        return 0;
    }

    std::cout << FAILED_TESTS << " test(s) failed. sh..\n";

    return 1;
}