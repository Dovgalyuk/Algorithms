add_executable(Lab6_Brute      main.cpp lcs_brute_force.cpp lcs_brute_wrapper.cpp)
add_executable(Lab6_DP         main.cpp lcs_dp.cpp lcs_dp_wrapper.cpp)
add_executable(Lab6_Generator  generator.cpp)
add_executable(Lab6_Benchmark  benchmark.cpp lcs_brute_force.cpp lcs_dp.cpp)

target_include_directories(Lab6_Brute     PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(Lab6_DP        PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(Lab6_Benchmark PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_test(NAME Lab6_Gen  COMMAND Lab6_Generator 20 ${CMAKE_CURRENT_BINARY_DIR}/test_input.txt)
add_test(NAME Lab6_Bench COMMAND Lab6_Benchmark ${CMAKE_CURRENT_BINARY_DIR}/results.csv)