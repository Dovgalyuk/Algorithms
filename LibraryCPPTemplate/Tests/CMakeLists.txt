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

#add_executable(TestVectorCPPTemplate vector.cpp)
#target_include_directories(TestVectorCPPTemplate PUBLIC ..)
#add_test(TestVectorCPPTemplate TestVectorCPPTemplate)
#set_tests_properties(TestVectorCPPTemplate PROPERTIES TIMEOUT 10)

# add_executable(TestPriorityQueueCPPTemplate priorityQueue.cpp)
# target_include_directories(TestPriorityQueueCPPTemplate PUBLIC ..)
# add_test(TestPriorityQueueCPPTemplate TestPriorityQueueCPPTemplate)
# set_tests_properties(TestPriorityQueueCPPTemplate PROPERTIES TIMEOUT 10)

#add_executable(TestGraphCPPTemplate graph.cpp)
#target_include_directories(TestGraphCPPTemplate PUBLIC ..)
#add_test(TestGraphCPPTemplate TestGraphCPPTemplate)
#set_tests_properties(TestGraphCPPTemplate PROPERTIES TIMEOUT 10)

add_executable(GeneratorCPPTemplate generator.cpp)
add_test(NAME GeneratorCPPTemplate COMMAND GeneratorCPPTemplate 1000000 data.txt)
set_tests_properties(GeneratorCPPTemplate PROPERTIES
        FIXTURES_SETUP AssociativeArrayData TIMEOUT 10
)

add_executable(TestAssociativeArrayCPPTemplate associativeArray.cpp)
target_include_directories(TestAssociativeArrayCPPTemplate PUBLIC ..)
add_test(TestAssociativeArrayCPPTemplate TestAssociativeArrayCPPTemplate)
set_tests_properties(TestAssociativeArrayCPPTemplate PROPERTIES
        FIXTURES_REQUIRED AssociativeArrayData
        TIMEOUT 10
)

add_executable(TestAssociativeArrayComparisonCPPTemplate associativeArrayComparison.cpp)
target_include_directories(TestAssociativeArrayComparisonCPPTemplate PUBLIC ..)
add_test(TestAssociativeArrayComparisonCPPTemplate TestAssociativeArrayComparisonCPPTemplate)

set_tests_properties(TestAssociativeArrayComparisonCPPTemplate PROPERTIES
        FIXTURES_REQUIRED AssociativeArrayData
        TIMEOUT 30
)