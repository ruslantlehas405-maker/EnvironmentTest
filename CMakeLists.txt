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

# --- Лабораторная 4: Boost ---
find_package(Boost 1.80.0 REQUIRED COMPONENTS program_options unit_test_framework date_time)

if(Boost_FOUND)
    add_library(lab4_core
        src/lab4/DateTimeConverter.cpp
    )
    target_include_directories(lab4_core PUBLIC src/lab4)
    target_link_libraries(lab4_core PUBLIC Boost::date_time)

    add_executable(lab4 src/lab4/main_lab4.cpp)
    target_link_libraries(lab4 PRIVATE lab4_core Boost::program_options)

    add_executable(lab4_tests src/lab4/tests_lab4.cpp)
    target_link_libraries(lab4_tests PRIVATE lab4_core Boost::unit_test_framework Boost::date_time)

    add_test(NAME Lab4Tests COMMAND lab4_tests)
endif()