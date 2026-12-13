add_executable(Lab4CPP main.cpp)
target_link_libraries(Lab4CPP PRIVATE LibraryCPPTemplate)

# Два дешёвых ребра дают путь короче прямого ребра.
add_test(NAME test_lab4_shorter_detour COMMAND Lab4CPP "${CMAKE_CURRENT_SOURCE_DIR}/input1.txt")
set_property(
    TEST test_lab4_shorter_detour
    PROPERTY PASS_REGULAR_EXPRESSION
    "^9\r?\nA -> B -> C -> D(\r?\n)?$"
)

# Нулевой вес ребра и изолированная вершина.
add_test(NAME test_lab4_zero_weight COMMAND Lab4CPP "${CMAKE_CURRENT_SOURCE_DIR}/input2.txt")
set_property(
    TEST test_lab4_zero_weight
    PROPERTY PASS_REGULAR_EXPRESSION
    "^0\r?\nNorth -> South(\r?\n)?$"
)

# Все конечные расстояния между разными вершинами отрицательны.
add_test(NAME test_lab4_negative_weights COMMAND Lab4CPP "${CMAKE_CURRENT_SOURCE_DIR}/input3.txt")
set_property(
    TEST test_lab4_negative_weights
    PROPERTY PASS_REGULAR_EXPRESSION
    "^-2\r?\nBeta -> Gamma(\r?\n)?$"
)

add_test(NAME test_lab4_no_path COMMAND Lab4CPP "${CMAKE_CURRENT_SOURCE_DIR}/input4.txt")
set_property(
    TEST test_lab4_no_path
    PROPERTY PASS_REGULAR_EXPRESSION
    "^NO PATH(\r?\n)?$"
)
