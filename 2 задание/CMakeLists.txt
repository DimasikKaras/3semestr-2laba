cmake_minimum_required(VERSION 4.0)
project(2_)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(2_
        hashTable.cpp
        hashTable.h
        set.cpp
        set.h
        syplList.cpp
        chainHashTable.cpp
        main.cpp)
