add_library(LibraryCPP INTERFACE)
target_include_directories(LibraryCPP INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(LibraryCPP INTERFACE LibraryCPPTemplate)

add_subdirectory(Tests)
