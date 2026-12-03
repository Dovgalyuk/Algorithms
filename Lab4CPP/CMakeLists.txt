cmake_minimum_required(VERSION 3.12)
project(LibraryCPPTemplate CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

set(LIB_DIR   ${CMAKE_SOURCE_DIR}/LibraryCPPTemplate)
set(LAB_DIR   ${CMAKE_SOURCE_DIR}/Lab4CPP)
set(TESTS_DIR ${LAB_DIR}/Tests)

add_executable(Kruskal main.cpp Pfirsich.cpp)
target_include_directories(Kruskal PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../LibraryCPPTemplate
        ${CMAKE_CURRENT_SOURCE_DIR})

function(add_kruskal_test n)
    add_test(NAME Kruskal_test${n}
            COMMAND ${CMAKE_COMMAND}
                    -DPROG=$<TARGET_FILE:Kruskal>
                    -DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/Tests/test${n}.txt
                    -DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/Tests/test${n}_out.txt
                    -P ${CMAKE_CURRENT_SOURCE_DIR}/RunTest.cmake)
endfunction()
foreach(n RANGE 1 20)
    add_kruskal_test(${n})
endforeach()