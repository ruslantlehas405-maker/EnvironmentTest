cmake_minimum_required(VERSION 3.10)
project(EnvironmentTest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab1
    src/lab1/main_lab1.cpp
    src/lab1/length.cpp
    src/lab1/tests_lab1.cpp
)

add_executable(lab2
    src/lab2/main_lab2.cpp
    src/lab2/mass.cpp
    src/lab2/tests_lab2.cpp
)

enable_testing()
add_test(NAME Lab1Tests COMMAND lab1 test)
add_test(NAME Lab2Tests COMMAND lab2 test)
add_executable(lab3
    src/lab3/main_lab3.cpp
    src/lab3/Sorting.cpp
    src/lab3/tests_lab3.cpp
)

add_test(NAME Lab3Tests COMMAND lab3 test)