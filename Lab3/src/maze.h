#ifndef MAZE_H
#define MAZE_H

#include <vector>
#include <string>
#include <cstdio>

typedef std::vector<std::string> Maze;
typedef std::vector<int> Parent;

bool readMaze(FILE* input, Maze& maze);
int findCell(const Maze& maze, char symbol);
bool findPath(const Maze& maze, int start, std::vector<int>& parent);
void restorePath(Maze& maze, int start, int finish, const std::vector<int>& parent);
void printMaze(const Maze& maze);

#endif