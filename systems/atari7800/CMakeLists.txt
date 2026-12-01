cpu6502_library(atari7800_cpu a78_)

add_library(atari7800_core STATIC runtime/cart.c runtime/machine.c runtime/maria.c
    ../atari2600/runtime/tia.c ../atari2600/runtime/riot.c ../atari2600/runtime/palette.c)
target_include_directories(atari7800_core PUBLIC runtime ../atari2600/runtime)
target_link_libraries(atari7800_core PUBLIC atari7800_cpu core)
add_executable(atari7800_headless tests/headless.c)
target_link_libraries(atari7800_headless PRIVATE atari7800_core)
cpu6502_library(atari7800_compat_cpu a78_compat_)
add_library(atari7800_compat STATIC tests/compat.c
    ../atari2600/runtime/atari.c ../atari2600/runtime/bus.c
    ../atari2600/runtime/cart.c ../atari2600/runtime/recomp_none.c)
target_include_directories(atari7800_compat PRIVATE ../atari2600/runtime)
target_link_libraries(atari7800_compat PRIVATE atari7800_compat_cpu core)
target_link_libraries(atari7800_headless PRIVATE atari7800_compat)
atari6502_link_headless_profile(atari7800)

if(TESTS)
    atari6502_diff_test(atari7800)
    foreach(test cart machine pokey)
        add_executable(atari7800_${test}_tests tests/${test}_tests.c)
        target_link_libraries(atari7800_${test}_tests PRIVATE atari7800_core)
        add_test(NAME atari7800_${test} COMMAND atari7800_${test}_tests)
    endforeach()
endif()
