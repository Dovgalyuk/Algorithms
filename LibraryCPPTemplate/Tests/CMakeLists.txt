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

add_executable(TestGraphCPPTemplate graph.cpp)
target_link_libraries(TestGraphCPPTemplate PRIVATE LibraryCPPTemplate)
add_test(NAME TestGraphCPPTemplate COMMAND TestGraphCPPTemplate)

add_executable(TestVectorCPPTemplate vector.cpp)
target_link_libraries(TestVectorCPPTemplate PRIVATE LibraryCPPTemplate)
add_test(NAME TestVectorCPPTemplate COMMAND TestVectorCPPTemplate)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(TestVectorCPPTemplate PRIVATE -Wno-self-assign-overloaded)
endif()

add_executable(TestBwaMapCPPTemplate bwamap.cpp)
target_link_libraries(TestBwaMapCPPTemplate PRIVATE LibraryCPPTemplate)
add_test(NAME Bwa_unit COMMAND TestBwaMapCPPTemplate)
add_test(NAME Bwa_scaling COMMAND TestBwaMapCPPTemplate --scaling)
set_tests_properties(Bwa_scaling PROPERTIES TIMEOUT 180)