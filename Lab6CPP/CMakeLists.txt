add_library(Lab6Lib STATIC brute_force.cpp dp_solver.cpp parser.cpp)
target_include_directories(Lab6Lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(TestLab6 test_main.cpp)
target_link_libraries(TestLab6 Lab6Lib)

add_executable(Lab6Bench benchmark.cpp)
target_link_libraries(Lab6Bench Lab6Lib)

add_test(NAME TestBruteForce COMMAND TestLab6 brute)
add_test(NAME TestDP COMMAND TestLab6 dp)
set_tests_properties(TestBruteForce TestDP PROPERTIES TIMEOUT 30)