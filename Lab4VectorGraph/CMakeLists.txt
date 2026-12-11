add_executable(graph_dijkstra main.cpp)

target_include_directories(graph_dijkstra PRIVATE
    ${CMAKE_SOURCE_DIR}/LibraryCPPTemplate
)

function(add_graph_dijkstra_test
    test_name
    input_file
    expected_file
    expected_exit_code
)
    add_test(
        NAME ${test_name}
        COMMAND ${CMAKE_COMMAND}
            -DPROGRAM=$<TARGET_FILE:graph_dijkstra>
            -DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/Tests/${input_file}
            -DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/Tests/${expected_file}
            -DEXPECTED_EXIT_CODE=${expected_exit_code}
            -P ${CMAKE_CURRENT_SOURCE_DIR}/CheckOutput.cmake
    )

    set_tests_properties(${test_name} PROPERTIES TIMEOUT 10)
endfunction()

add_graph_dijkstra_test(
    GraphBasicPath
    basic.txt
    basic.expected.txt
    0
)

add_graph_dijkstra_test(
    GraphNoPath
    no_path.txt
    no_path.expected.txt
    0
)

add_graph_dijkstra_test(
    GraphEqualPaths
    equal_paths.txt
    equal_paths.expected.txt
    0
)

add_graph_dijkstra_test(
    GraphStartEqualsFinish
    start_equals_finish.txt
    start_equals_finish.expected.txt
    0
)

add_graph_dijkstra_test(
    GraphZeroWeights
    zero_weights.txt
    zero_weights.expected.txt
    0
)

add_graph_dijkstra_test(
    GraphLargeDistance
    large_distance.txt
    large_distance.expected.txt
    0
)

add_graph_dijkstra_test(
    GraphWithCycle
    cycle.txt
    cycle.expected.txt
    0
)

add_graph_dijkstra_test(
    GraphInvalidFormat
    invalid_format.txt
    invalid_format.expected.txt
    1
)

add_graph_dijkstra_test(
    GraphUnknownEdgeVertex
    unknown_edge_vertex.txt
    unknown_edge_vertex.expected.txt
    1
)

add_graph_dijkstra_test(
    GraphUnknownRequestedVertex
    unknown_requested_vertex.txt
    unknown_requested_vertex.expected.txt
    1
)

add_graph_dijkstra_test(
    GraphDuplicateVertexNames
    duplicate_vertex_names.txt
    duplicate_vertex_names.expected.txt
    1
)

add_graph_dijkstra_test(
    GraphNegativeWeight
    negative_weight.txt
    negative_weight.expected.txt
    1
)

add_graph_dijkstra_test(
    GraphUnreachableNegativeWeight
    unreachable_negative_weight.txt
    unreachable_negative_weight.expected.txt
    1
)

add_graph_dijkstra_test(
    GraphWeightOutOfRange
    weight_out_of_range.txt
    weight_out_of_range.expected.txt
    1
)
