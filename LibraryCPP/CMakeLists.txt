add_library(LibraryCPP STATIC array.cpp list.cpp queue.cpp stack.cpp vector.cpp)

if(ENABLE_LAB3_TESTS)
    add_subdirectory(Tests)
endif()
