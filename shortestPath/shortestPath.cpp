// File: shortestPath.cpp
// This file implements the BFS algorithm for finding the shortest clear path from top-left to bottom-right in a binary matrix with 8-directional movement.

#include <fstream>   // for file input and output operations
#include <iostream>  // for standard input and output streams
#include <queue>     // for the BFS queue
#include <vector>    // for 2D vector representing the matrix
#include <tuple>     // to store state {r, c, distance} in the queue
#include <utility>   // for std::pair<int,int> representing matrix coordinates
#include <algorithm> // for utility functions like min/max for bounds checking
#include "shortestPath.h"

// Implements 8-directional BFS to find the shortest path from (0,0) to (n-1,n-1)
// @param grid Reference to 2D vector representing the binary matrix
// @param path Optional pointer to store the actual path coordinates
// @return Length of shortest path, or -1 if no path exists
int Solution::shortestPathBinaryMatrix(std::vector<std::vector<int> > &grid, std::vector<std::pair<int, int> > *path) {
    int n = grid.size();

    // Check if start or end is blocked (must be 0)
    if (grid[0][0] == 1 || grid[n - 1][n - 1] == 1) {
        return -1;
    }

    // Define 8 possible movement directions (including diagonals)
    std::vector<std::pair<int, int> > directions = {
        {-1, -1}, {-1, 0}, {-1, 1}, // top-left, top, top-right
        {0, -1}, {0, 1}, // left, right
        {1, -1}, {1, 0}, {1, 1} // bottom-left, bottom, bottom-right
    };

    // Parent tracking for path reconstruction - stores the parent coordinates for each cell
    std::vector<std::vector<std::pair<int, int> > > parent(
        n, std::vector<std::pair<int, int> >(n, std::make_pair(-1, -1)));

    // BFS queue stores (row, column, current_path_length)
    std::queue<std::tuple<int, int, int> > q;
    q.push(std::make_tuple(0, 0, 1));
    grid[0][0] = 1; // Mark start cell as visited
    parent[0][0] = std::make_pair(0, 0); // Start node points to itself

    // Process BFS queue until empty or target found
    while (!q.empty()) {
        // Extract current position and distance from queue
        auto current = q.front();
        int r = std::get<0>(current);
        int c = std::get<1>(current);
        int dist = std::get<2>(current);
        q.pop();

        // Check if reached destination (bottom-right corner)
        if (r == n - 1 && c == n - 1) {
            // Reconstruct path if requested
            if (path != nullptr) {
                path->clear();
                int cur_r = r, cur_c = c;

                // Backtrack from end to start using parent pointers
                while (cur_r != 0 || cur_c != 0) {
                    path->push_back(std::make_pair(cur_r, cur_c));
                    auto parent_cell = parent[cur_r][cur_c];
                    cur_r = parent_cell.first;
                    cur_c = parent_cell.second;
                }
                path->push_back(std::make_pair(0, 0)); // Add start node
                std::reverse(path->begin(), path->end()); // Reverse to get start -> end order
            }
            return dist;
        }

        // Explore all 8 neighboring cells
        for (auto direction: directions) {
            int dr = direction.first;
            int dc = direction.second;
            int nr = r + dr; // new row
            int nc = c + dc; // new column

            // Check if neighbor is within bounds and is a clear path
            if (nr >= 0 && nr < n && nc >= 0 && nc < n && grid[nr][nc] == 0) {
                // Mark neighbor as visited and enqueue for further exploration
                grid[nr][nc] = 1;
                parent[nr][nc] = std::make_pair(r, c); // Store parent for path reconstruction
                q.push(std::make_tuple(nr, nc, dist + 1));
            }
        }
    }

    // No path found if BFS completes without reaching destination
    return -1;
}

// Reads matrix from file and finds shortest path using BFS
// @param filename Path to the input file containing matrix data
// @return Shortest path length, or -1 for file/format errors
int Solution::solveFromFile(const std::string &filename) {
    // Open input file
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Cannot open file " << filename << std::endl;
        return -1;
    }

    int n;
    file >> n; // Read matrix size from first line

    // Validate matrix size
    if (n <= 0) {
        std::cout << "Error: Invalid matrix size " << n << std::endl;
        file.close();
        return -1;
    }

    // Read N x N matrix data
    std::vector<std::vector<int> > grid(n, std::vector<int>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (!(file >> grid[i][j])) {
                std::cout << "Error: Failed to read matrix data" << std::endl;
                file.close();
                return -1;
            }
        }
    }
    file.close();

    // Create copy of grid since BFS modifies the input (marks visited cells)
    std::vector<std::vector<int> > gridCopy = grid;

    // Compute and return shortest path using BFS
    return shortestPathBinaryMatrix(gridCopy);
}
