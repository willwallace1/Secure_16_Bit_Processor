cmake_minimum_required(VERSION 3.16)

project(Secure16BitProcessor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_executable(simulator_tests
    src/cpp/simulator/architecture/register.cpp
    src/cpp/simulator/architecture/program_counter.cpp
    src/cpp/simulator/architecture/status_flags.cpp
    src/cpp/simulator/architecture/stack_pointer.cpp
    src/cpp/simulator/architecture/link_register.cpp
    src/cpp/simulator/architecture/instruction_memory.cpp
    src/cpp/simulator/architecture/data_memory.cpp
    src/cpp/simulator/architecture/processor.cpp
    src/cpp/simulator/decoder/instruction_decoder.cpp
    src/cpp/simulator/alu/alu.cpp
    src/cpp/simulator/tests/test_main.cpp
    src/cpp/simulator/architecture/tests/test_register.cpp
    src/cpp/simulator/architecture/tests/test_program_counter.cpp
    src/cpp/simulator/architecture/tests/test_status_flags.cpp
    src/cpp/simulator/architecture/tests/test_stack_pointer.cpp
    src/cpp/simulator/architecture/tests/test_link_register.cpp
    src/cpp/simulator/architecture/tests/test_instruction_memory.cpp
    src/cpp/simulator/architecture/tests/test_data_memory.cpp
    src/cpp/simulator/architecture/tests/test_processor.cpp
    src/cpp/simulator/decoder/tests/test_instruction_decoder.cpp
    src/cpp/simulator/alu/tests/test_alu.cpp
    src/cpp/simulator/architecture/tests/test_execute_instructions.cpp
    src/cpp/simulator/architecture/tests/test_fetch_execute.cpp
)

target_include_directories(simulator_tests PRIVATE
    src/cpp/simulator/tests
)

add_test(NAME simulator_tests COMMAND simulator_tests)