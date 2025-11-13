cmake_minimum_required(VERSION 3.28)
project(sem3_lab3_master)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(sem3_lab3_master
        AlphabeticalIndex.h
        DynamicArray.h
        main.cpp
        SortedSequence.h
        Test.cpp
        Test.h
        TestAlphabeticalIndex.cpp
        TestAlphabeticalIndex.h
        TestSortedSequence.cpp
        TestSortedSequence.h
        menu.h
)
