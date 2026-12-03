#include "maze.h"

#include <iostream>
#include <cstdio>

int main(int argc, char** argv)
{
    if (argc < 2)
        return 1;

    FILE* input = fopen(argv[1], "r");

    if (!input)
        return 1;

    Maze maze;

    if (!readMaze(input, maze)) {
        fclose(input);
        return 1;
    }

    fclose(input);

    int start = findCell(maze, 'X');
    int finish = findCell(maze, 'Y');

    if (start == -1 || finish == -1)
        return 1;

    Parent parent(maze.size() * maze[0].size(), -1);

    if (!findPath(maze, start, parent)) {
        std::cout << "IMPOSSIBLE\n";
        return 0;
    }

    restorePath(maze, start, finish, parent);
    printMaze(maze);

    return 0;
}