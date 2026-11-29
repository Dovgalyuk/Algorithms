add_executable(Lab3 main.cpp)

target_link_libraries(Lab3 PRIVATE LibraryCPPClass)

add_test(
    NAME Lab3
    COMMAND Lab3 "${CMAKE_CURRENT_SOURCE_DIR}/input.txt"
)

add_test(
    NAME Lab3_Basic
    COMMAND Lab3 "${CMAKE_CURRENT_SOURCE_DIR}/input_basic.txt"
)

add_test(
    NAME Lab3_NoExit
    COMMAND Lab3 "${CMAKE_CURRENT_SOURCE_DIR}/input_no_exit.txt"
)

add_test(
    NAME Lab3_3D
    COMMAND Lab3 "${CMAKE_CURRENT_SOURCE_DIR}/input_3d.txt"
)

add_test(
    NAME Lab3_MultiplePaths
    COMMAND Lab3 "${CMAKE_CURRENT_SOURCE_DIR}/input_multiple_paths.txt"
)

set_tests_properties(Lab3_Basic PROPERTIES
    PASS_REGULAR_EXPRESSION "5"
)

set_tests_properties(Lab3_NoExit PROPERTIES
    PASS_REGULAR_EXPRESSION "No exit found"
)

set_tests_properties(Lab3_3D PROPERTIES
    PASS_REGULAR_EXPRESSION "7"
)

set_tests_properties(Lab3_MultiplePaths PROPERTIES
    PASS_REGULAR_EXPRESSION "5"
)