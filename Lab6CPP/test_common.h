#ifndef TEST_COMMON_H
#define TEST_COMMON_H

#include "solver.h"
#include <string>

using SolveFunc = Int(*)(const std::vector<Int>&, const std::vector<char>&);
using ExprFunc = std::string(*)(const std::vector<Int>&, const std::vector<char>&);

void runTests(SolveFunc solve, ExprFunc getExpr, const std::string& algoName);

#endif