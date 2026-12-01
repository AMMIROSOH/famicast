execute_process(COMMAND "${PROGRAM}" ${ARGS}
    RESULT_VARIABLE status OUTPUT_VARIABLE output ERROR_VARIABLE error)
if(NOT status STREQUAL "0")
    message(FATAL_ERROR "Cartridge lockstep failed (${status}):\n${output}${error}")
endif()

if(NOT output MATCHES "compiled cycles=([0-9]+) total cycles=([1-9][0-9]*)")
    message(FATAL_ERROR "Missing cycle counts:\n${output}")
endif()
math(EXPR coverage "100 * ${CMAKE_MATCH_1} / ${CMAKE_MATCH_2}")
# Most fixture cycles run in bank 1. This floor allows mapper/DMA fallback,
# but rejects a run that falls back to the interpreter for that bank.
if(coverage LESS 70)
    message(FATAL_ERROR "Compiled cycle share ${coverage}% is below 70%:\n${output}")
endif()
message(STATUS "Compiled cycle share: ${coverage}%\n${output}")
