add_executable(HexPath main.cpp)
target_link_libraries(HexPath PRIVATE LibraryCPPTemplate)

foreach(case single across detour reverse zero diagonal wide_cost negative outside truncated trailing)
    set(check "-DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/tests/${case}.out")
    if(case MATCHES "^(negative|outside|truncated|trailing)$")
        set(check "-DEXPECTED_EXIT=1")
    endif()
    add_test(NAME hex_${case}_lab_4 COMMAND ${CMAKE_COMMAND}
        "-DPROGRAM=$<TARGET_FILE:HexPath>"
        "-DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/tests/${case}.txt"
        ${check} -P ${CMAKE_CURRENT_SOURCE_DIR}/../Lab3CPP/run_test.cmake)
endforeach()
