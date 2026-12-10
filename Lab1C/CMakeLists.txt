add_executable(Lab1C lab1.cpp)
target_include_directories(Lab1C PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../LibraryCPPTemplate
    ${CMAKE_CURRENT_SOURCE_DIR}/../LibraryCPP)
target_link_libraries(Lab1C
    LibraryCPPTemplate
    LibraryCPP)

add_test(NAME Test1
         COMMAND Lab1C ${CMAKE_CURRENT_SOURCE_DIR}/test1.txt)
set_property(TEST Test1 PROPERTY
    PASS_REGULAR_EXPRESSION "= 10")

add_test(NAME Test2
         COMMAND Lab1C ${CMAKE_CURRENT_SOURCE_DIR}/test2.txt)
set_property(TEST Test2 PROPERTY
    PASS_REGULAR_EXPRESSION "= 8")

add_test(NAME Test3
         COMMAND Lab1C ${CMAKE_CURRENT_SOURCE_DIR}/test3.txt)
set_property(TEST Test3 PROPERTY
    PASS_REGULAR_EXPRESSION "= 12")

add_test(NAME Test4
         COMMAND Lab1C ${CMAKE_CURRENT_SOURCE_DIR}/test4.txt)
set_property(TEST Test4 PROPERTY
    PASS_REGULAR_EXPRESSION "= 5")

add_test(NAME Test5
         COMMAND Lab1C ${CMAKE_CURRENT_SOURCE_DIR}/test5.txt)
set_property(TEST Test5 PROPERTY
    PASS_REGULAR_EXPRESSION "не найдено")

add_test(NAME Test6
         COMMAND Lab1C ${CMAKE_CURRENT_SOURCE_DIR}/test6.txt)
set_property(TEST Test6 PROPERTY
    PASS_REGULAR_EXPRESSION "= 7")

add_test(NAME Test7
         COMMAND Lab1C ${CMAKE_CURRENT_SOURCE_DIR}/test7.txt)
set_property(TEST Test7 PROPERTY
    PASS_REGULAR_EXPRESSION "= 3")

add_test(NAME Test8
         COMMAND Lab1C ${CMAKE_CURRENT_SOURCE_DIR}/test8.txt)
set_property(TEST Test8 PROPERTY
    PASS_REGULAR_EXPRESSION "= 30")

add_executable(TestGraphAPI test_graph_api.cpp)
target_include_directories(TestGraphAPI PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../LibraryCPPTemplate
    ${CMAKE_CURRENT_SOURCE_DIR}/../LibraryCPP)
target_link_libraries(TestGraphAPI
    LibraryCPPTemplate
    LibraryCPP)

add_test(NAME TestGraphAPI COMMAND TestGraphAPI)