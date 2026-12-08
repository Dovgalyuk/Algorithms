add_executable(BwaLab bwa_lab.cpp)
target_link_libraries(BwaLab PRIVATE LibraryCPPTemplate)

add_test(NAME Bwa_unit COMMAND BwaLab --unit)
add_test(NAME Bwa_scaling COMMAND BwaLab --scaling)
add_test(NAME Bwa_large COMMAND BwaLab --large "${CMAKE_CURRENT_BINARY_DIR}/million.tsv")
set_tests_properties(Bwa_large PROPERTIES LABELS large)
set_tests_properties(Bwa_scaling Bwa_large PROPERTIES TIMEOUT 180)
