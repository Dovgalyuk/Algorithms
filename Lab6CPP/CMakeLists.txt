add_executable(Lab6_Brute main_brute.cpp lcs.cpp)
add_executable(Lab6_DP main_dp.cpp lcs.cpp)
add_executable(Lab6_Generator generator.cpp)
add_executable(Lab6_Benchmark benchmark.cpp lcs.cpp)

target_include_directories(Lab6_Brute PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(Lab6_DP PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(Lab6_Benchmark PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_test(NAME Lab6_Gen COMMAND Lab6_Generator 20 ${CMAKE_CURRENT_BINARY_DIR}/test_input.txt)
add_test(NAME Lab6_Bench COMMAND Lab6_Benchmark ${CMAKE_CURRENT_BINARY_DIR}/results.csv)