# The HuC6280 (the PC Engine's CPU) (included from ../../CMakeLists.txt,
# which sets GEN_DIR, for the systems that use it). Knows no machine: the
# system implements huc6280_read/write/idle (huc6280_cpu.h).

# The instruction templates (huc6280.c), for the interpreter's switch and
# recompilers, so instruction semantics exist once.
add_library(huc6280_templates STATIC huc6280.c)
target_include_directories(huc6280_templates PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(huc6280_templates PUBLIC recomp_template)

add_executable(huc6280_gen huc6280_gen.c)
target_link_libraries(huc6280_gen PRIVATE huc6280_templates)

# WORKING_DIRECTORY: see cpu/6502/CMakeLists.txt
add_custom_command(
    OUTPUT ${GEN_DIR}/huc6280_switch.inc
    COMMAND ${CMAKE_COMMAND} -E make_directory ${GEN_DIR}
    COMMAND huc6280_gen ${GEN_DIR}/huc6280_switch.inc
    DEPENDS huc6280_gen
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Generating the HuC6280 interpreter's opcode switch")

# The interpreter (huc6280_cpu.c) and the instruction helpers (huc6280_ops.h).
add_library(huc6280 STATIC huc6280_cpu.c ${GEN_DIR}/huc6280_switch.inc)
target_include_directories(huc6280 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} PRIVATE ${GEN_DIR})

if(TESTS)
    # SingleStepTests huc6280 on a flat bus (tests/pce/test_cpu.py)
    add_executable(huc6280_tests huc6280_tests.c)
    target_link_libraries(huc6280_tests PRIVATE huc6280)
endif()
