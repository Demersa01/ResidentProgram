cmake_minimum_required(VERSION 4.0)
project(ResidentProgram)

set(CMAKE_CXX_STANDARD 14)

include_directories(program)

add_executable(ResidentProgram
        program/adminOptions.cpp
        program/main.cpp
        program/NeighborLog.h
        program/showMainMenu.cpp
        program/userService.cpp)
