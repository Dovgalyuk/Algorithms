if(NOT DEFINED PROGRAM)
    message(FATAL_ERROR "PROGRAM is not specified")
endif()

if(NOT DEFINED INPUT)
    message(FATAL_ERROR "INPUT is not specified")
endif()

if(NOT DEFINED EXPECTED)
    message(FATAL_ERROR "EXPECTED is not specified")
endif()

if(NOT DEFINED EXPECTED_EXIT_CODE)
    set(EXPECTED_EXIT_CODE 0)
endif()

execute_process(
    COMMAND "${PROGRAM}" "${INPUT}"
    RESULT_VARIABLE result_code
    OUTPUT_VARIABLE actual_output
    ERROR_VARIABLE error_output
)

if(NOT "${result_code}" STREQUAL "${EXPECTED_EXIT_CODE}")
    message(FATAL_ERROR
        "Program finished with exit code ${result_code}, "
        "but ${EXPECTED_EXIT_CODE} was expected.\n"
        "Standard output:\n${actual_output}\n"
        "Standard error:\n${error_output}"
    )
endif()

file(READ "${EXPECTED}" expected_output)

string(REPLACE "\r" "" actual_output "${actual_output}")
string(REPLACE "\r" "" expected_output "${expected_output}")

string(STRIP "${actual_output}" actual_output)
string(STRIP "${expected_output}" expected_output)

if(NOT actual_output STREQUAL expected_output)
    message(FATAL_ERROR
        "Output is incorrect.\n"
        "Expected:\n${expected_output}\n\n"
        "Actual:\n${actual_output}\n"
    )
endif()
