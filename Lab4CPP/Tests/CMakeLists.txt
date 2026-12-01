add_executable(MyTestLab4CPP tests.cpp)

add_test(
        NAME MyTestLab4CPP
        COMMAND MyTestLab4CPP $<TARGET_FILE:Lab4CPP>
)

set_tests_properties( MyTestLab4CPP PROPERTIES WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} )