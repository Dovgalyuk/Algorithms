add_test(NAME GeneratorComparisonCPPTemplate COMMAND GeneratorCPPTemplate 1000000 data.txt)
set_tests_properties(GeneratorComparisonCPPTemplate PROPERTIES
        FIXTURES_SETUP ComparisonData TIMEOUT 10
)

add_executable(TestAssociativeArrayComparisonCPPTemplate associativeArrayComparison.cpp)
target_include_directories(TestAssociativeArrayComparisonCPPTemplate PUBLIC ../LibraryCPPTemplate)
add_test(NAME TestAssociativeArrayComparisonCPPTemplate COMMAND TestAssociativeArrayComparisonCPPTemplate)

set_tests_properties(TestAssociativeArrayComparisonCPPTemplate PROPERTIES
        FIXTURES_REQUIRED AssociativeArrayData
        TIMEOUT 30
)