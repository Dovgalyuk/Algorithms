add_executable(Lab6CPP lab6.cpp)
target_include_directories(Lab6CPP PRIVATE ../LibraryCPP)
target_link_libraries(Lab6CPP LibraryCPP)
target_compile_features(Lab6CPP PRIVATE cxx_std_17)
if(MINGW)
    target_link_options(Lab6CPP PRIVATE -municode)
endif()

add_test(NAME HuffmanEncode COMMAND Lab6CPP encode
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/input.txt
    ${CMAKE_CURRENT_BINARY_DIR}/example.huf)
set_tests_properties(HuffmanEncode PROPERTIES FIXTURES_SETUP HuffmanArchive TIMEOUT 10)

add_test(NAME HuffmanDecode COMMAND Lab6CPP decode
    ${CMAKE_CURRENT_BINARY_DIR}/example.huf
    ${CMAKE_CURRENT_BINARY_DIR}/restored.txt)
set_tests_properties(HuffmanDecode PROPERTIES
    FIXTURES_REQUIRED HuffmanArchive FIXTURES_SETUP HuffmanRestored TIMEOUT 10)

add_test(NAME HuffmanCompare COMMAND ${CMAKE_COMMAND} -E compare_files
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/input.txt
    ${CMAKE_CURRENT_BINARY_DIR}/restored.txt)
set_tests_properties(HuffmanCompare PROPERTIES FIXTURES_REQUIRED HuffmanRestored TIMEOUT 10)

add_test(NAME HuffmanNoArguments COMMAND Lab6CPP)
add_test(NAME HuffmanTooFewArguments COMMAND Lab6CPP encode)
add_test(NAME HuffmanTooManyArguments COMMAND Lab6CPP encode input output extra)
add_test(NAME HuffmanWrongMode COMMAND Lab6CPP wrong
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/input.txt
    ${CMAKE_CURRENT_BINARY_DIR}/wrong-mode.huf)

# A regular file cannot have a child: these paths are guaranteed to fail.
add_test(NAME HuffmanMissingInput COMMAND Lab6CPP encode
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/input.txt/missing
    ${CMAKE_CURRENT_BINARY_DIR}/missing-input.huf)
add_test(NAME HuffmanBadOutput COMMAND Lab6CPP encode
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/input.txt
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/input.txt/output.huf)
add_test(NAME HuffmanInvalidArchive COMMAND Lab6CPP decode
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/input.txt
    ${CMAKE_CURRENT_BINARY_DIR}/invalid-restored.txt)

set_tests_properties(HuffmanNoArguments HuffmanTooFewArguments
    HuffmanTooManyArguments HuffmanWrongMode HuffmanMissingInput
    HuffmanBadOutput HuffmanInvalidArchive PROPERTIES WILL_FAIL TRUE TIMEOUT 10)

# Use a disposable copy so a regression cannot overwrite the source fixture.
add_test(NAME HuffmanPrepareSameFile COMMAND ${CMAKE_COMMAND} -E copy
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/input.txt
    ${CMAKE_CURRENT_BINARY_DIR}/same-file.txt)
set_tests_properties(HuffmanPrepareSameFile PROPERTIES
    FIXTURES_SETUP HuffmanSameFile TIMEOUT 10)

add_test(NAME HuffmanSameFile COMMAND Lab6CPP encode
    ${CMAKE_CURRENT_BINARY_DIR}/same-file.txt
    ${CMAKE_CURRENT_BINARY_DIR}/same-file.txt)
set_tests_properties(HuffmanSameFile PROPERTIES
    FIXTURES_REQUIRED HuffmanSameFile WILL_FAIL TRUE TIMEOUT 10)

add_test(NAME HuffmanSameFileUnchanged COMMAND ${CMAKE_COMMAND} -E compare_files
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/input.txt
    ${CMAKE_CURRENT_BINARY_DIR}/same-file.txt)
set_tests_properties(HuffmanSameFileUnchanged PROPERTIES
    FIXTURES_REQUIRED HuffmanSameFile DEPENDS HuffmanSameFile TIMEOUT 10)
