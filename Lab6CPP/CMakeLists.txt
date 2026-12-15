add_executable(TestBruteForce test_main.cpp brute_force.cpp parser.cpp)
target_include_directories(TestBruteForce PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(TestDP test_main.cpp dp_solver.cpp parser.cpp)
target_include_directories(TestDP PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(BenchBrute bench_main.cpp brute_force.cpp parser.cpp)
target_include_directories(BenchBrute PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(BenchDP bench_main.cpp dp_solver.cpp parser.cpp)
target_include_directories(BenchDP PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_test(NAME TestBruteForce COMMAND TestBruteForce)
add_test(NAME TestDP COMMAND TestDP)
set_tests_properties(TestBruteForce TestDP PROPERTIES TIMEOUT 30)