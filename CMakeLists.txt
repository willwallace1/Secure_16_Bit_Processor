cmake_minimum_required(VERSION 3.16)

project(Secure16BitProcessor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_executable(simulator_tests
    src/cpp/simulator/register.cpp
    src/cpp/simulator/program_counter.cpp
    src/cpp/simulator/tests/test_main.cpp
    src/cpp/simulator/tests/test_register.cpp
    src/cpp/simulator/tests/test_program_counter.cpp
)

add_test(NAME simulator_tests COMMAND simulator_tests)