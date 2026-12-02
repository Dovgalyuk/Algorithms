execute_process(
    COMMAND "${PROGRAM}" "${INPUT}"
    RESULT_VARIABLE status
    OUTPUT_VARIABLE output
    ERROR_VARIABLE error
)

set(expected_status 0)
if(NOT EXPECTED_ERROR STREQUAL "")
    set(expected_status 1)
    string(APPEND EXPECTED_ERROR "\n")
endif()
if(NOT EXPECTED STREQUAL "")
    string(REPLACE "," "\n" EXPECTED "${EXPECTED}")
    string(APPEND EXPECTED "\n")
endif()

if(NOT status STREQUAL expected_status
   OR NOT output STREQUAL EXPECTED
   OR NOT error STREQUAL EXPECTED_ERROR)
    message(FATAL_ERROR
        "Expected status ${expected_status}, got ${status}\n"
        "Expected stdout: [${EXPECTED}]\nActual stdout: [${output}]\n"
        "Expected stderr: [${EXPECTED_ERROR}]\nActual stderr: [${error}]")
endif()
