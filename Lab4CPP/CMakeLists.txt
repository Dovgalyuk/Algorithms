add_executable(MaxFlow max_flow.cpp)

target_link_libraries(MaxFlow PRIVATE LibraryCPPTemplate)

add_test(
    NAME MaxFlowTest1
    COMMAND MaxFlow "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input1.txt"
)

set_tests_properties(
    MaxFlowTest1
    PROPERTIES PASS_REGULAR_EXPRESSION "2"
)

add_test(
    NAME MaxFlowTest2
    COMMAND MaxFlow "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input2.txt"
)

set_tests_properties(
    MaxFlowTest2
    PROPERTIES PASS_REGULAR_EXPRESSION "15"
)

add_test(
    NAME MaxFlowTest3
    COMMAND MaxFlow "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input3.txt"
)

set_tests_properties(
    MaxFlowTest3
    PROPERTIES PASS_REGULAR_EXPRESSION "0"
)
add_test(
    NAME MaxFlowTest4
    COMMAND MaxFlow "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input4.txt"
)

set_tests_properties(
    MaxFlowTest4
    PROPERTIES PASS_REGULAR_EXPRESSION "7"
)

add_test(
    NAME MaxFlowTest5
    COMMAND MaxFlow "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input5.txt"
)

set_tests_properties(
    MaxFlowTest5
    PROPERTIES PASS_REGULAR_EXPRESSION "4"
)

add_test(
    NAME MaxFlowTest6
    COMMAND MaxFlow "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input6.txt"
)

set_tests_properties(
    MaxFlowTest6
    PROPERTIES PASS_REGULAR_EXPRESSION "9"
)

add_test(
    NAME MaxFlowTest7
    COMMAND MaxFlow "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input7.txt"
)

set_tests_properties(
    MaxFlowTest7
    PROPERTIES PASS_REGULAR_EXPRESSION "6"
)

add_test(
    NAME MaxFlowTest8
    COMMAND MaxFlow "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input8.txt"
)

set_tests_properties(
    MaxFlowTest8
    PROPERTIES PASS_REGULAR_EXPRESSION "0"
)

add_test(
    NAME MaxFlowTest9
    COMMAND MaxFlow "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input9.txt"
)

set_tests_properties(
    MaxFlowTest9
    PROPERTIES PASS_REGULAR_EXPRESSION "7"
)

add_test(
    NAME MaxFlowTest10
    COMMAND MaxFlow "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input10.txt"
)

set_tests_properties(
    MaxFlowTest10
    PROPERTIES PASS_REGULAR_EXPRESSION "4"
)

add_test(
    NAME MaxFlowTest11
    COMMAND MaxFlow "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input11.txt"
)

set_tests_properties(
    MaxFlowTest11
    PROPERTIES PASS_REGULAR_EXPRESSION "10"
)

add_test(
    NAME MaxFlowTest12
    COMMAND MaxFlow "${CMAKE_CURRENT_SOURCE_DIR}/Tests/input12.txt"
)

set_tests_properties(
    MaxFlowTest12
    PROPERTIES PASS_REGULAR_EXPRESSION "2"
)