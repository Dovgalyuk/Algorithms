cmake_minimum_required(VERSION 3.12)
project(Lab4CPP CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Kruskal main.cpp Pfirsich.cpp)
target_include_directories(Kruskal PUBLIC ../LibraryCPPTemplate)

enable_testing()

function(add_kruskal_test n)
    add_test(
        NAME Kruskal_test${n}
        COMMAND ${CMAKE_COMMAND}
            -DPROG=$<TARGET_FILE:Kruskal>
            -DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/Tests/test${n}.txt
            -DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/Tests/test${n}_out.txt
            -P "${CMAKE_CURRENT_SOURCE_DIR}/RunTest.cmake"
    )
endfunction()

foreach(n RANGE 1 20)
    add_kruskal_test(${n})
endforeach()