add_executable(Lab4CPP main.cpp)
target_include_directories(Lab4CPP PUBLIC ../LibraryCPPTemplate)

add_test(NAME TestLab4_1 COMMAND Lab4CPP ${CMAKE_CURRENT_SOURCE_DIR}/input1.txt)
set_property(TEST TestLab4_1 PROPERTY PASS_REGULAR_EXPRESSION "^23[\r\n]*$")

add_test(NAME TestLab4_2 COMMAND Lab4CPP ${CMAKE_CURRENT_SOURCE_DIR}/input2.txt)
set_property(TEST TestLab4_2 PROPERTY PASS_REGULAR_EXPRESSION "^20[\r\n]*$")

add_test(NAME TestLab4_3 COMMAND Lab4CPP ${CMAKE_CURRENT_SOURCE_DIR}/input3.txt)
set_property(TEST TestLab4_3 PROPERTY PASS_REGULAR_EXPRESSION "^0[\r\n]*$")
