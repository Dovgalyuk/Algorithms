cmake_minimum_required(VERSION 3.10)
project(Lab4CPP)

set(CMAKE_CXX_STANDARD 17)

add_executable(lab4 lab4.cpp)
target_link_libraries(lab4 PRIVATE LibraryCPPTemplate)

enable_testing()

add_test(NAME Lab4_Test1 COMMAND lab4 ${CMAKE_CURRENT_SOURCE_DIR}/input1.txt)

add_test(NAME Lab4_Test2 COMMAND lab4 ${CMAKE_CURRENT_SOURCE_DIR}/input2.txt)

add_test(NAME Lab4_Test3 COMMAND lab4 ${CMAKE_CURRENT_SOURCE_DIR}/input3.txt)
