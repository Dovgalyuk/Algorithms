add_executable(Lab4 main.cpp)
target_include_directories(Lab4 PRIVATE ../LibraryCPPTemplate)

add_test(NAME Lab4Test1
    COMMAND Lab4 "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input1.txt")
set_tests_properties(Lab4Test1 PROPERTIES PASS_REGULAR_EXPRESSION "Minimum cost: 9")

add_test(NAME Lab4Test2
    COMMAND Lab4 "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input2.txt")
set_tests_properties(Lab4Test2 PROPERTIES PASS_REGULAR_EXPRESSION "Minimum cost: 13")

add_test(NAME Lab4Test3
    COMMAND Lab4 "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input3.txt")
set_tests_properties(Lab4Test3 PROPERTIES PASS_REGULAR_EXPRESSION "Minimum cost: 9")

add_test(NAME Lab4Test4
    COMMAND Lab4 "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input4.txt")
set_tests_properties(Lab4Test4 PROPERTIES PASS_REGULAR_EXPRESSION "Minimum cost: 16")

add_test(NAME Lab4Test5
    COMMAND Lab4 "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input5.txt")
set_tests_properties(Lab4Test5 PROPERTIES PASS_REGULAR_EXPRESSION "Minimum cost: 15")