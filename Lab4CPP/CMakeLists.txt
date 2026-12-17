add_executable(Floyd floyd.cpp)
target_link_libraries(Floyd PRIVATE LibraryCPPTemplate)

add_test(NAME TestFloydExample COMMAND Floyd "${CMAKE_CURRENT_SOURCE_DIR}/tests/example.txt")
set_tests_properties(TestFloydExample PROPERTIES
    PASS_REGULAR_EXPRESSION "^9[\r\n]+A -> B -> C -> D[\r\n]*$"
    TIMEOUT 5
)

add_test(NAME TestFloydDirectedCycle COMMAND Floyd "${CMAKE_CURRENT_SOURCE_DIR}/tests/cycle.txt")
set_tests_properties(TestFloydDirectedCycle PROPERTIES
    PASS_REGULAR_EXPRESSION "^9[\r\n]+B -> C -> D -> A[\r\n]*$"
    TIMEOUT 5
)

add_test(NAME TestFloydDisconnected COMMAND Floyd "${CMAKE_CURRENT_SOURCE_DIR}/tests/disconnected.txt")
set_tests_properties(TestFloydDisconnected PROPERTIES
    PASS_REGULAR_EXPRESSION "^6[\r\n]+Start -> Right -> End[\r\n]*$"
    TIMEOUT 5
)

add_test(NAME TestFloydNoPath COMMAND Floyd "${CMAKE_CURRENT_SOURCE_DIR}/tests/no_path.txt")
set_tests_properties(TestFloydNoPath PROPERTIES
    PASS_REGULAR_EXPRESSION "^No path[\r\n]*$"
    TIMEOUT 5
)

add_test(NAME TestFloydZero COMMAND Floyd "${CMAKE_CURRENT_SOURCE_DIR}/tests/zero.txt")
set_tests_properties(TestFloydZero PROPERTIES
    PASS_REGULAR_EXPRESSION "^0[\r\n]+Hill -> River[\r\n]*$"
    TIMEOUT 5
)

add_test(NAME TestFloydNegative COMMAND Floyd "${CMAKE_CURRENT_SOURCE_DIR}/tests/negative.txt")
set_tests_properties(TestFloydNegative PROPERTIES
    PASS_REGULAR_EXPRESSION "^-2[\r\n]+Two -> Three[\r\n]*$"
    TIMEOUT 5
)

add_test(NAME TestFloydNegativeCycle COMMAND Floyd "${CMAKE_CURRENT_SOURCE_DIR}/tests/negative_cycle.txt")
set_tests_properties(TestFloydNegativeCycle PROPERTIES
    PASS_REGULAR_EXPRESSION "^Negative cycle[\r\n]*$"
    TIMEOUT 5
)

add_test(NAME TestFloydLargeDistance COMMAND Floyd "${CMAKE_CURRENT_SOURCE_DIR}/tests/large_distance.txt")
set_tests_properties(TestFloydLargeDistance PROPERTIES
    PASS_REGULAR_EXPRESSION "^4000000000[\r\n]+Alpha -> Beta -> Gamma[\r\n]*$"
    TIMEOUT 5
)
