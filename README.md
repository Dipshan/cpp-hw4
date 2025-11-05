# CS501 HW4

### Author: Deepshan Adhikari
### Email: deepadh@siue.edu
### Student ID: 800846035

---

### Project Description
- This is a C++ program that solves the Shortest Path in Binary Matrix problem using Breadth-First Search (BFS).
- The program finds the shortest clear path from the top-left corner (0,0) to the bottom-right corner (n-1,n-1) in an n×n binary matrix.
- A clear path consists only of 0-valued cells and allows 8-directional movement (including diagonals).
- The program continuously reads matrix files from user input and displays the shortest path length until the user enters "END".

---

### Features
The program provides the following functionalities:
1. **8-Directional Path Finding:** Supports movement in all 8 directions (cardinal + diagonals)
2. **Optimal Path Guarantee:** BFS algorithm ensures shortest path finding
3. **Binary Matrix Processing:** Handles grids with 0 (clear) and 1 (blocked) cells
4. **Input Validation:** Comprehensive checks for file access and matrix integrity

---

### Algorithm & Data Structures

```
Core BFS components:

std::queue<std::tuple<int, int, int>>  // (row, col, distance)
std::vector<std::vector<int>>          // Binary matrix representation
std::vector<std::pair<int, int>>       // 8 movement directions
```

```
Possible Movement Directions:

(-1,-1) (-1,0) (-1,1)   // Top-left, Top, Top-right
(0,-1)         (0,1)    // Left, Right  
(1,-1)  (1,0)  (1,1)    // Bottom-left, Bottom, Bottom-right
```

---

### Project Structure
```
HW4/
 |- CMakeLists.txt
 |- input/
      |- 1.txt
      |- 2.txt
      |- 3.txt
      |- 4.txt
      |- 5.txt      
      |- 6.txt
      |- 7.txt
      |- 8.txt
      |- 9.txt      
      |- 47.txt
      |- 63.txt
 |- shortestPath/
      |- shortestPath.cpp   // Implementation of BFS algorithm and file processing
      |- shortestPath.h    // Header file with class definition for Solution
 |- main.cpp              // Main program with user interface
 |- README.md
 ```

 ---

### How to Compile and Run
This program is designed to be compiled and run using **CLion IDE**. But can also be use in **VSCode**.
1. Open the project in CLion or VSCode.
2. Click on green play button on top of main.cpp file to run the code.
3. Click on red stop button to terminate the process.
4. File Path: Use ```../input/1.txt``` format for input.

---

### Input File Format
The program accepts various input formats by extracting only '0' and '1' characters:

Format (with dimension):
```
3
0 0 0
1 1 0  
1 1 0  

6
0 1 1 0 1 1 
0 1 0 1 0 1
0 1 0 1 1 0
0 1 1 0 1 0
1 0 1 0 1 0
1 1 0 1 1 0

10
0 0 0 0 1 1 1 1 1 0
1 1 1 1 0 1 1 1 0 1
1 1 0 0 0 0 1 0 1 0 
0 1 0 1 1 1 0 1 1 0
0 0 0 0 1 1 1 1 1 0
0 1 1 1 1 1 1 1 1 0
0 1 1 1 1 1 1 1 1 0
0 1 1 1 1 1 1 1 1 0
0 1 1 1 1 1 1 1 1 0
1 1 1 1 1 1 1 1 1 0
```

---

### Output Format
The program outputs the shortest path length in the format:
```
Shortest Path in a Binary Matrix
--------------------------------------------------
Enter input file name (or 'END' to exit):
../input/1.txt
--------------------------------------------------
Path Length: 2
[0, 0]
[1, 1]
--------------------------------------------------
Enter input file name (or 'END' to exit):
../input/6.txt
--------------------------------------------------
Path Length: 14
[0, 0]
[1, 0]
[2, 0]
[3, 1]
[3, 2]
[2, 3]
[1, 2]
[0, 3]
[0, 4]
[1, 5]
[2, 5]
[3, 5]
[4, 5]
[5, 5]
--------------------------------------------------
Enter input file name (or 'END' to exit):
END
Program terminated.
```