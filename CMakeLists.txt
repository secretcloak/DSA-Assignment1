cmake_minimum_required(VERSION 3.16)
project(Assignment1 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(assignment1_lib
        Luqman-Shahzad_507599_polynomial.cpp
        Luqman-Shahzad_507599_texteditor.cpp
        Luqman-Shahzad_507599_uno.cpp)
target_include_directories(assignment1_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(Assignment1 main.cpp)
target_link_libraries(Assignment1 PRIVATE assignment1_lib)

enable_testing()
add_executable(assignment1_tests tests/tests.cpp)
target_link_libraries(assignment1_tests PRIVATE assignment1_lib)
add_test(NAME assignment1_tests COMMAND assignment1_tests)
