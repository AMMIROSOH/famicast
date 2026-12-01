cpu6502_library(atari5200_cpu a52_)
add_library(atari5200_core STATIC runtime/antic.c runtime/cart.c runtime/gtia.c runtime/machine.c)
target_include_directories(atari5200_core PUBLIC runtime)
target_link_libraries(atari5200_core PUBLIC atari5200_cpu cpu6502_profile core)
add_executable(atari5200_headless tests/headless.c)
target_link_libraries(atari5200_headless PRIVATE atari5200_core)


add_executable(atari5200recomp recomp/main.c)
target_link_libraries(atari5200recomp PRIVATE atari5200_core cpu6502_recomp)

function(atari5200_recompile name rom)
    get_filename_component(rom "${rom}" ABSOLUTE BASE_DIR "${CMAKE_SOURCE_DIR}")
    set(out "${GEN_DIR}/${name}.c")
    set(args "")
    set(trace "")
    if(EXISTS "${CMAKE_BINARY_DIR}/${name}.trace")
        set(trace "${CMAKE_BINARY_DIR}/${name}.trace")
    elseif(AUTO_HINTS)
        set(trace "${GEN_DIR}/${name}.trace")
        if(ARGC GREATER 2)
            set(boot "${ARGV2}")
            set(firmware "${ARGV2}")
        else()
            set(boot --cart-boot)
        endif()
        set(trace_args ${boot} "${rom}" ${AUTO_HINTS_FRAMES})
        add_custom_command(OUTPUT "${trace}"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${GEN_DIR}"
            COMMAND atari5200_headless ${trace_args} --trace "${trace}"
            DEPENDS "atari5200_headless" "${rom}" ${firmware}
            WORKING_DIRECTORY "${CMAKE_BINARY_DIR}" VERBATIM)
    endif()
    if(trace)
        list(APPEND args --trace "${trace}")
    endif()
    if(NOT EMBED_ROM)
        list(APPEND args --no-rom)
    endif()
    add_custom_command(OUTPUT "${out}"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${GEN_DIR}"
        COMMAND atari5200recomp "${rom}" "${out}" ${args}
        DEPENDS atari5200recomp "${rom}" ${trace}
        WORKING_DIRECTORY "${CMAKE_BINARY_DIR}" VERBATIM)
    add_executable(${name}_headless "${CMAKE_SOURCE_DIR}/systems/atari5200/tests/headless.c" "${out}")
    target_link_libraries(${name}_headless PRIVATE atari5200_core)
    target_compile_definitions(${name}_headless PRIVATE ATARI_RECOMPILED=1)
endfunction()

if(TESTS)
    add_executable(atari5200_random_rom tests/random_rom.c)
    set(fixture "${GEN_DIR}/atari5200_fixture.a52")
    set(fixture_bios "${GEN_DIR}/atari5200_fixture.bios")
    add_custom_command(OUTPUT "${fixture}" "${fixture_bios}"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${GEN_DIR}"
        COMMAND atari5200_random_rom "${fixture}" "${fixture_bios}"
        DEPENDS atari5200_random_rom WORKING_DIRECTORY "${CMAKE_BINARY_DIR}" VERBATIM)
    function(atari5200_test_recompile)
        set(AUTO_HINTS ON)
        set(AUTO_HINTS_FRAMES 4)
        set(EMBED_ROM ON)
        atari5200_recompile(atari5200_fixture "${fixture}" "${fixture_bios}")
    endfunction()
    atari5200_test_recompile()
    add_test(NAME atari5200_recompiler COMMAND ${CMAKE_COMMAND}
        "-DPROGRAM=$<TARGET_FILE:atari5200_fixture_headless>"
        "-DARGS=--embedded;${fixture_bios};20;--diff"
        -P "${CMAKE_SOURCE_DIR}/cmake/check_atari_recompile.cmake")
    add_executable(atari5200_machine_tests tests/machine_tests.c)
    target_link_libraries(atari5200_machine_tests PRIVATE atari5200_core)
    add_test(NAME atari5200_machine COMMAND atari5200_machine_tests)
endif()
