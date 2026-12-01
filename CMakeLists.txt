cmake_minimum_required(VERSION 3.16)
project(Chip8 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)


add_library(chip8 Chip8.cpp Display.cpp)
target_include_directories(chip8 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})


add_executable(chip8_tests tests/test_cpu.cpp)
add_test(NAME cpu_tests COMMAND chip8_tests)

target_link_libraries(chip8_tests PRIVATE chip8)


