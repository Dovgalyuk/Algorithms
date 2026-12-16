add_subdirectory(Tests)
add_library(LibraryCPPTemplate INTERFACE)
target_include_directories(LibraryCPPTemplate INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(TestGraphAPI tests/TestGraph.cpp)
target_include_directories(TestGraphAPI PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(TestGraphAPI
    LibraryCPPTemplate)

add_test(NAME TestGraphAPI COMMAND TestGraphAPI)