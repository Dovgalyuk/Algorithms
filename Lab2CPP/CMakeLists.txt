add_executable(Lab2CPP lab2.cpp)
target_compile_features(Lab2CPP PRIVATE cxx_std_11)
target_include_directories(Lab2CPP PRIVATE ../LibraryCPP)
target_link_libraries(Lab2CPP PRIVATE LibraryCPP)

function(add_forth_test name expected)
    add_test(NAME Lab2CPP_${name}
        COMMAND ${CMAKE_COMMAND}
            "-DPROGRAM=$<TARGET_FILE:Lab2CPP>"
            "-DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/${name}.txt"
            "-DEXPECTED=${expected}"
            "-DEXPECTED_ERROR=${ARGN}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/check_forth.cmake")
endfunction()

add_forth_test(example_rot "1,3,2")
add_forth_test(example_dup "1,2,3,6")
add_forth_test(stack_words "2,3,2,9")
add_forth_test(arithmetic "-5,12,2,1,0")
add_forth_test(underflow "" "rot: Stack underflow")
add_forth_test(division_by_zero "" "/: Division by zero")
add_forth_test(unknown_word "" "12: Unknown command")
