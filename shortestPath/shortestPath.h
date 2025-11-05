// File: shortestPath.h
// This file declares the Solution class which provides methods to find the shortest clear path in a binary matrix using Breadth-First Search (BFS).

#ifndef SHORTEST_PATH_H
#define SHORTEST_PATH_H

#include <string>    // defines the std::string class, used for handling text data
#include <vector>    // defines the std::vector class, a dynamic array that can grow or shrink in size
#include <utility>   // for std::pair<int,int> representing matrix coordinates


class Solution {
public:
    // Implements BFS algorithm to find the shortest path from (0,0) to (n-1,n-1) in an n x n binary matrix with 8-directional movement
    // @param grid Reference to a 2D vector representing the binary matrix
    // @param path Optional pointer to store the actual path coordinates
    // @return Length of shortest clear path, or -1 if no path exists
    int shortestPathBinaryMatrix(std::vector<std::vector<int> > &grid,
                                 std::vector<std::pair<int, int> > *path = nullptr);

    // Handles file I/O, parses the matrix data, validates input, and calls the BFS algorithm to find the shortest path
    // @param filename Name of the input file containing matrix data
    // @return Length of shortest clear path, or -1 for errors
    int solveFromFile(const std::string &filename);
};

#endif
