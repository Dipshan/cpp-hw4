cmake_minimum_required(VERSION 4.0)
project(HW4)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(shortestPath)

add_executable(HW4
        shortestPath/shortestPath.cpp
        shortestPath/shortestPath.h
        main.cpp)