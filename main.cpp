// File: main.cpp
// Description:
// - Entry point of the application.
// - This program continuously reads matrix files from user input.
// - It processes them to find the shortest clear path, and displays results until the user enters "END".

#include <iostream> // for standard input and output streams
#include <string>   // defines the std::string class, which is used for handling text data
#include <fstream>  // for file existence check
#include <vector>   // for storing path coordinates
#include <utility>  // for std::pair<int,int> representing matrix coordinates
#include "shortestPath/shortestPath.h"

// Helper function to check if file exists
bool fileExists(const std::string &filename) {
    std::ifstream file(filename);
    return file.good();
}

// Main program function - entry point of the application
int main() {
    std::string filename;
    // Create Solution object to handle pathfinding operations
    Solution solver;

    std::cout << "Shortest Path in a Binary Matrix" << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << "Enter input file name (or 'END' to exit):" << std::endl;

    // Continuous loop to process multiple files until user enters "END"
    while (std::cin >> filename && filename != "END") {
        // Check if file exists before processing
        if (!fileExists(filename)) {
            std::cout << "Error: Cannot open file: " << filename << std::endl;
        } else {
            // Read the matrix from file
            std::ifstream file(filename);
            int n;
            file >> n;

            std::vector<std::vector<int> > grid(n, std::vector<int>(n));
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    file >> grid[i][j];
                }
            }
            file.close();

            // Create copy for BFS
            std::vector<std::vector<int> > gridCopy = grid;

            // Find the shortest path and capture the actual path coordinates
            std::vector<std::pair<int, int> > actualPath;
            int result = solver.shortestPathBinaryMatrix(gridCopy, &actualPath);

            // Display the result in the exact format shown
            std::cout << "--------------------------------------------------" << std::endl;

            if (result == -1) {
                std::cout << "Path not found!" << std::endl;
            } else {
                std::cout << "Path Length: " << result << std::endl;
            }

            // Display path coordinates in [row, col] format
            if (result != -1) {
                for (const auto &coord: actualPath) {
                    std::cout << "[" << coord.first << ", " << coord.second << "]" << std::endl;
                }
            }
        }

        std::cout << "--------------------------------------------------" << std::endl;
        std::cout << "Enter input file name (or 'END' to exit):" << std::endl;
    }

    std::cout << "Program terminated." << std::endl;
    return 0;
}
