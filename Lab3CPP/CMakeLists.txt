add_executable(Lab3CPP lab3.cpp)

target_include_directories(Lab3CPP PUBLIC ../LibraryCPP)
target_link_libraries(Lab3CPP LibraryCPP)

function(add_lab3_test name file expected)
    add_test(
        NAME ${name}
        COMMAND Lab3CPP
        ${CMAKE_CURRENT_SOURCE_DIR}/Tests/${file}
    )

    set_tests_properties(${name} PROPERTIES
        PASS_REGULAR_EXPRESSION "^${expected}[\r\n]*$"
        TIMEOUT 5
    )
endfunction()

add_lab3_test(TestLab3CPP input.txt "2")
add_lab3_test(TestLab3CPPImpossible impossible.txt "IMPOSSIBLE")
add_lab3_test(TestLab3CPPSameVertex same_vertex.txt "0")
add_lab3_test(TestLab3CPPDirectPath direct_path.txt "1")
add_lab3_test(TestLab3CPPLongPath long_path.txt "4")