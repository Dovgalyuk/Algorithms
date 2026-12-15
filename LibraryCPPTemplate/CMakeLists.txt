add_subdirectory(Tests)
add_library(LibraryCPPTemplate INTERFACE)
target_include_directories(LibraryCPPTemplate INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(TestGraph TestGraph.cpp)
target_include_directories(TestGraph PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(TestGraph
    LibraryCPPTemplate)

add_test(NAME TestGraphAPI COMMAND TestGraph)