cmake_minimum_required(VERSION 4.0)
project(lavirint)

set(CMAKE_CXX_STANDARD 14)

include_directories(lavirint)

add_executable(lavirint
        lavirint/cell.cpp
        lavirint/cell.hpp
        lavirint/gameStats.hpp
        lavirint/main.cpp
        lavirint/maze.cpp
        lavirint/maze.hpp
        lavirint/Coordinate.h)
