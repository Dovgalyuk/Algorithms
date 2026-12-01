add_library(Lab6Lib STATIC brute_force.cpp dp_solver.cpp parser.cpp)
target_include_directories(Lab6Lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(TestBruteForce test_brute.cpp)
target_link_libraries(TestBruteForce Lab6Lib)

add_executable(TestDP test_dp.cpp)
target_link_libraries(TestDP Lab6Lib)

add_executable(Lab6Bench benchmark.cpp)
target_link_libraries(Lab6Bench Lab6Lib)

add_test(NAME TestBruteForce COMMAND TestBruteForce)
add_test(NAME TestDP COMMAND TestDP)
set_tests_properties(TestBruteForce TestDP PROPERTIES TIMEOUT 30)