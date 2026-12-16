add_executable(Lab4Floyd floyd.cpp)
target_include_directories(Lab4Floyd PRIVATE ../LibraryCPPTemplate)
target_compile_features(Lab4Floyd PRIVATE cxx_std_11)
target_compile_definitions(Lab4Floyd PRIVATE DEFAULT_INPUT_FILE="${CMAKE_CURRENT_SOURCE_DIR}/input.txt")

function(floyd_test name input expected status)
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/${name}.txt" "${input}")
    add_test(NAME ${name} COMMAND ${CMAKE_COMMAND}
        "-DPROGRAM=$<TARGET_FILE:Lab4Floyd>"
        "-DINPUT=${CMAKE_CURRENT_BINARY_DIR}/${name}.txt"
        "-DOUTPUT=${CMAKE_CURRENT_BINARY_DIR}/${name}.out"
        "-DEXPECTED=${expected}" "-DSTATUS=${status}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/check.cmake")
endfunction()
set(example "A -> A: 0 | A\nA -> B: 4 | A B\nA -> C: 2 | A B C\nB -> A: NO PATH\nB -> B: 0 | B\nB -> C: -2 | B C\nC -> A: NO PATH\nC -> B: NO PATH\nC -> C: 0 | C\n")
add_test(NAME FloydExample COMMAND ${CMAKE_COMMAND}
    "-DPROGRAM=$<TARGET_FILE:Lab4Floyd>"
    "-DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/input.txt"
    "-DOUTPUT=${CMAKE_CURRENT_BINARY_DIR}/example.out"
    "-DEXPECTED=${example}" -DSTATUS=0
    -P "${CMAKE_CURRENT_SOURCE_DIR}/check.cmake")
floyd_test(FloydZero "2 1\nA B\nA B 0\n" "A -> A: 0 | A\nA -> B: 0 | A B\nB -> A: NO PATH\nB -> B: 0 | B\n" 0)
floyd_test(FloydDisconnected "2 0 A B" "A -> A: 0 | A\nA -> B: NO PATH\nB -> A: NO PATH\nB -> B: 0 | B\n" 0)
floyd_test(FloydNegativeCycle "2 2 A B A B -1 B A -1" "A -> A: NEGATIVE CYCLE\nA -> B: NEGATIVE CYCLE\nB -> A: NEGATIVE CYCLE\nB -> B: NEGATIVE CYCLE\n" 0)
floyd_test(FloydIsolatedCycle "2 1 A B A A -1" "A -> A: NEGATIVE CYCLE\nA -> B: NO PATH\nB -> A: NO PATH\nB -> B: 0 | B\n" 0)
floyd_test(FloydEmpty "0 0" "" 0)
floyd_test(FloydSingle "1 0 A" "A -> A: 0 | A\n" 0)
floyd_test(FloydRepeatedEdge "2 2 A B A B 5 A B 2" "A -> A: 0 | A\nA -> B: 2 | A B\nB -> A: NO PATH\nB -> B: 0 | B\n" 0)
floyd_test(FloydDuplicateName "2 0 A A" "" 1)
floyd_test(FloydUnknownVertex "2 1 A B A C 3" "" 1)
floyd_test(FloydIncomplete "2 1 A B A B" "" 1)
floyd_test(FloydNegativeSize "-1 0" "" 1)
floyd_test(FloydFiveVertices "5 5 A B C D E A B 1 B C 1 C D 1 D E 1 A E 9"
[=[
A -> A: 0 | A
A -> B: 1 | A B
A -> C: 2 | A B C
A -> D: 3 | A B C D
A -> E: 4 | A B C D E
B -> A: NO PATH
B -> B: 0 | B
B -> C: 1 | B C
B -> D: 2 | B C D
B -> E: 3 | B C D E
C -> A: NO PATH
C -> B: NO PATH
C -> C: 0 | C
C -> D: 1 | C D
C -> E: 2 | C D E
D -> A: NO PATH
D -> B: NO PATH
D -> C: NO PATH
D -> D: 0 | D
D -> E: 1 | D E
E -> A: NO PATH
E -> B: NO PATH
E -> C: NO PATH
E -> D: NO PATH
E -> E: 0 | E
]=] 0)
