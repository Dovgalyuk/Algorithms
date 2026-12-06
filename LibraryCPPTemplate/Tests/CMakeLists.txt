# add_executable(TestArrayCPPTemplate array.cpp)
# target_include_directories(TestArrayCPPTemplate PUBLIC ..)
# add_test(TestArrayCPPTemplate TestArrayCPPTemplate)

# add_executable(TestListCPPTemplate list.cpp)
# target_include_directories(TestListCPPTemplate PUBLIC ..)
# add_test(TestListCPPTemplate TestListCPPTemplate)

# add_executable(TestQueueCPPTemplate queue.cpp)
# target_include_directories(TestQueueCPPTemplate PUBLIC ..)
# add_test(TestQueueCPPTemplate TestQueueCPPTemplate)
# set_tests_properties(TestQueueCPPTemplate PROPERTIES TIMEOUT 10)

# add_executable(TestStackCPPTemplate stack.cpp)
# target_include_directories(TestStackCPPTemplate PUBLIC ..)
# add_test(TestStackCPPTemplate TestStackCPPTemplate)

# add_executable(TestVectorCPPTemplate vector.cpp)
# target_include_directories(TestVectorCPPTemplate PUBLIC ..)
# add_test(TestVectorCPPTemplate TestVectorCPPTemplate)
# set_tests_properties(TestVectorCPPTemplate PROPERTIES TIMEOUT 10)

add_executable(TestGraph graph.cpp)
target_link_libraries(TestGraph PRIVATE LibraryCPPTemplate)
add_test(NAME graph_operations_lab_4 COMMAND TestGraph operations)
add_test(NAME graph_iterator_lab_4 COMMAND TestGraph iterator)
add_test(NAME graph_streams_lab_4 COMMAND TestGraph streams)

add_executable(TestVectorCases vector_cases.cpp)
target_link_libraries(TestVectorCases PRIVATE LibraryCPPTemplate)
add_test(NAME template_vector_cases_lab_4 COMMAND TestVectorCases)
