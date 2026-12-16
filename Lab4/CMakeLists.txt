add_executable(Lab4
    src/main.cpp
    src/ford_fulkerson.cpp
)

target_include_directories(Lab4 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/../LibraryCPPTemplate
)

target_compile_features(Lab4 PRIVATE cxx_std_20)

function(add_max_flow_test test_name expected_flow)
    add_test(
        NAME ${test_name}
        COMMAND Lab4 ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/${test_name}.in
    )
    set_tests_properties(${test_name} PROPERTIES
        PASS_REGULAR_EXPRESSION "Maximum flow: ${expected_flow}"
    )
endfunction()

add_max_flow_test(max_flow_classic_23 23)
add_max_flow_test(max_flow_simple_5 5)
add_max_flow_test(max_flow_no_path 0)
add_max_flow_test(max_flow_multiple_paths 5)

add_test(
    NAME max_flow_negative_capacity
    COMMAND Lab4 ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/max_flow_negative_capacity.in
)
set_tests_properties(max_flow_negative_capacity PROPERTIES WILL_FAIL TRUE)
