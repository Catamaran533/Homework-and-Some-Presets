cmake_minimum_required(VERSION 4.3)
project(ForGithub)

set(CMAKE_CXX_STANDARD 23)

add_executable(ForGithub main.cpp
        MessageService.h
        MessageService.cpp
        User.cpp
        User.h
        Message.h
        Message.cpp
        doctest.h
        tests.cpp
        Email.h
        Email.cpp)
