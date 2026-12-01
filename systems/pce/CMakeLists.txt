# PC Engine / TurboGrafx-16 (#69): opt-in (SYSTEMS=pce) until its release
# phase. The machine (runtime/) on the HuC6280 (cpu/huc6280).
add_library(pcecore STATIC runtime/pce.c runtime/video.c runtime/psg.c)
target_include_directories(pcecore PUBLIC runtime)
target_link_libraries(pcecore PUBLIC huc6280 core)
if(NOT MSVC)
    target_link_libraries(pcecore PUBLIC m)  # psg.c
endif()

add_library(pce_recomp_none STATIC runtime/recomp_none.c)
target_link_libraries(pce_recomp_none PUBLIC pcecore)

add_executable(pce_headless tests/headless.c)
target_link_libraries(pce_headless PRIVATE pcecore pce_recomp_none)

add_executable(pcerecomp recomp/main.c)
target_link_libraries(pcerecomp PRIVATE pcecore pce_recomp_none huc6280_templates)

# pce_recompile(NAME ROM): generates ${GEN_DIR}/NAME.c with pcerecomp and
# builds NAME_headless. AUTO_HINTS traces the ROM in the interpreter first; a
# NAME.misses file next to the program is always read. ROMS does not reach it
# until the system has its detector (#69, P5).
function(pce_recompile name rom)
    set(played ${CMAKE_BINARY_DIR}/${name}.misses)
    if(NOT EXISTS ${played})
        file(TOUCH ${played})
    endif()
    set(args --misses ${played})
    set(deps "${rom}" pcerecomp ${played})
    if(AUTO_HINTS)
        set(trace ${GEN_DIR}/${name}.trace)
        add_custom_command(OUTPUT ${trace}
            COMMAND pce_headless "${rom}" ${AUTO_HINTS_FRAMES} - --play --misses ${trace}
            DEPENDS "${rom}" pce_headless
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR} VERBATIM
            COMMENT "Tracing ${name} in the interpreter")
        list(APPEND args --misses ${trace})
        list(APPEND deps ${trace})
    endif()
    set(out ${GEN_DIR}/${name}.c)
    add_custom_command(OUTPUT ${out}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${GEN_DIR}
        COMMAND pcerecomp "${rom}" -o ${out} ${args}
        DEPENDS ${deps}
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR} VERBATIM
        COMMENT "Recompiling ${name}")
    add_library(${name}_code STATIC ${out})
    target_link_libraries(${name}_code PUBLIC pcecore)
    add_executable(${name}_headless ${CMAKE_SOURCE_DIR}/systems/pce/tests/headless.c)
    target_link_libraries(${name}_headless PRIVATE pcecore ${name}_code)
endfunction()

if(TESTS)
    add_executable(pce_machine_test tests/machine_test.c)
    target_link_libraries(pce_machine_test PRIVATE pcecore pce_recomp_none)
    add_test(NAME pce_machine COMMAND pce_machine_test)
    add_executable(pce_psg_test tests/psg_test.c)
    target_link_libraries(pce_psg_test PRIVATE pcecore pce_recomp_none)
    add_test(NAME pce_psg COMMAND pce_psg_test)

    # A HuCard of random instructions, recompiled for the lockstep test.
    add_executable(pce_random_rom tests/random_rom.c)
    target_link_libraries(pce_random_rom PRIVATE huc6280_templates)
    set(random ${GEN_DIR}/pcetest_random.pce)
    add_custom_command(OUTPUT ${random}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${GEN_DIR}
        COMMAND pce_random_rom ${random}
        DEPENDS pce_random_rom
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR} VERBATIM)
    set(AUTO_HINTS ON)  # the trace finds the pages switched in at run time
    set(AUTO_HINTS_FRAMES 300)
    pce_recompile(pcetest_random ${random})
endif()
