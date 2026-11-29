cmake_minimum_required(VERSION 4.3)
project(ForGithub)

set(CMAKE_CXX_STANDARD 23)

add_executable(ForGithub main.cpp
        Heap.h
        Heap.cpp
        PriorityQueue.h
        PriorityQueue.cpp)
