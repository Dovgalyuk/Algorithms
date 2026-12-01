#ifndef SOLVER_H
#define SOLVER_H

#include <vector>
#include <string>

using Int = __int128_t;

void parseExpression(const std::string& s, std::vector<Int>& nums, std::vector<char>& ops);
Int solveBrute(const std::vector<Int>& nums, const std::vector<char>& ops);
Int solveDP(const std::vector<Int>& nums, const std::vector<char>& ops);
void printInt(Int x);
std::string getOptimalExpression(const std::vector<Int>& nums, const std::vector<char>& ops);
std::string getOptimalExpressionBrute(const std::vector<Int>& nums, const std::vector<char>& ops);
Int evaluateExpression(const std::string& s);

#endif