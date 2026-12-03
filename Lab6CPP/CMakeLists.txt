add_library(Lab6Lib STATIC brute_force.cpp dp_solver.cpp parser.cpp)
target_include_directories(Lab6Lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(TestBruteForce test_main.cpp brute_force.cpp parser.cpp)
target_compile_definitions(TestBruteForce PRIVATE TEST_BRUTE)
target_compile_definitions(TestBruteForce PRIVATE "ALGO_NAME=\"Brute Force\"")
target_include_directories(TestBruteForce PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(TestDP test_main.cpp brute_force.cpp dp_solver.cpp parser.cpp)
target_compile_definitions(TestDP PRIVATE "ALGO_NAME=\"Dynamic Programming\"")
target_include_directories(TestDP PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(Lab6Bench benchmark.cpp)
target_link_libraries(Lab6Bench Lab6Lib)

add_test(NAME TestBruteForce COMMAND TestBruteForce)
add_test(NAME TestDP COMMAND TestDP)
set_tests_properties(TestBruteForce TestDP PROPERTIES TIMEOUT 30)