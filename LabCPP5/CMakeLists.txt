cmake_minimum_required(VERSION 3.15)
project(Lab5CPP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

add_library(SplayLib STATIC splay_set.cpp)
target_include_directories(SplayLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(GenSplayData generator.cpp)
add_executable(SplayTest test.cpp)
add_executable(SplayBenchmark benchmark.cpp)

target_link_libraries(SplayTest PRIVATE SplayLib)
target_link_libraries(SplayBenchmark PRIVATE SplayLib)

set(DATA "${CMAKE_CURRENT_BINARY_DIR}/data")
file(MAKE_DIRECTORY "${DATA}")

enable_testing()

add_test(NAME GEN_asc COMMAND GenSplayData "${DATA}/mixed_asc.txt" 20000 asc)
add_test(NAME GEN_desc COMMAND GenSplayData "${DATA}/mixed_desc.txt" 20000 desc)
add_test(NAME GEN_zigzag COMMAND GenSplayData "${DATA}/mixed_zigzag.txt" 20000 zigzag)
add_test(NAME GEN_random COMMAND GenSplayData "${DATA}/mixed_random.txt" 20000 random)
set_tests_properties(GEN_asc GEN_desc GEN_zigzag GEN_random PROPERTIES FIXTURES_SETUP gen)

add_test(NAME CONTAINER_TEST COMMAND SplayTest)

add_test(NAME BENCHMARK COMMAND SplayBenchmark --out "${CMAKE_CURRENT_BINARY_DIR}/benchmark.csv" "${DATA}/mixed_random.txt")
set_tests_properties(BENCHMARK PROPERTIES FIXTURES_REQUIRED gen)

add_test(NAME GEN_BENCH_asc COMMAND GenSplayData "${DATA}/bench_asc.txt" 1000000 asc)
add_test(NAME GEN_BENCH_desc COMMAND GenSplayData "${DATA}/bench_desc.txt" 1000000 desc)
add_test(NAME GEN_BENCH_zigzag COMMAND GenSplayData "${DATA}/bench_zigzag.txt" 1000000 zigzag)
add_test(NAME GEN_BENCH_random COMMAND GenSplayData "${DATA}/bench_random.txt" 1000000 random)
set_tests_properties(GEN_BENCH_asc GEN_BENCH_desc GEN_BENCH_zigzag GEN_BENCH_random PROPERTIES FIXTURES_SETUP genbench)

add_test(NAME BENCHMARK_FULL COMMAND SplayBenchmark --out "${CMAKE_CURRENT_BINARY_DIR}/benchmark_full.csv" "${DATA}/bench_asc.txt" "${DATA}/bench_desc.txt" "${DATA}/bench_zigzag.txt" "${DATA}/bench_random.txt")
set_tests_properties(BENCHMARK_FULL PROPERTIES FIXTURES_REQUIRED genbench)

set_tests_properties(GEN_asc GEN_desc GEN_zigzag GEN_random BENCHMARK PROPERTIES TIMEOUT 60)
set_tests_properties(GEN_BENCH_asc GEN_BENCH_desc GEN_BENCH_zigzag GEN_BENCH_random BENCHMARK_FULL PROPERTIES TIMEOUT 1800)