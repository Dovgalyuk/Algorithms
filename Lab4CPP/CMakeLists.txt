cmake_minimum_required(VERSION 3.12)
project(LibraryCPPTemplate CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
enable_testing()

set(LIB_DIR   ${CMAKE_SOURCE_DIR}/LibraryCPPTemplate)
set(LAB_DIR   ${CMAKE_SOURCE_DIR}/Lab4CPP)
set(TESTS_DIR ${LAB_DIR}/Tests)

add_executable(VectorTest ${LIB_DIR}/Tests/vector.cpp)
target_include_directories(VectorTest PRIVATE ${LIB_DIR})
add_test(NAME VectorTest COMMAND VectorTest)

add_executable(GraphTest ${LIB_DIR}/Tests/graph.cpp)
target_include_directories(GraphTest PRIVATE ${LIB_DIR})
add_test(NAME GraphTest COMMAND GraphTest)

add_executable(Kruskal ${LAB_DIR}/main.cpp ${LAB_DIR}/Pfirsich.cpp)
target_include_directories(Kruskal PRIVATE ${LIB_DIR} ${LAB_DIR})

foreach(i RANGE 1 20)
    if(EXISTS ${TESTS_DIR}/test${i}.txt AND EXISTS ${TESTS_DIR}/test${i}_out.txt)
        add_test(NAME Kruskal_test${i}
                 COMMAND ${CMAKE_COMMAND}
                         -DPROG=$<TARGET_FILE:Kruskal>
                         -DINPUT=${TESTS_DIR}/test${i}.txt
                         -DEXPECTED=${TESTS_DIR}/test${i}_out.txt
                         -P ${LAB_DIR}/RunTest.cmake)
    endif()
endforeach()