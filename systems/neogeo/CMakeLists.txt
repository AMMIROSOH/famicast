m68k_library(neogeo_m68k neogeo_)
z80_library(neogeo_z80 neogeo_)
add_library(neogeo_catalog STATIC runtime/detect.c runtime/games.c)
target_include_directories(neogeo_catalog PUBLIC runtime)
target_link_libraries(neogeo_catalog PUBLIC core)
add_library(neogeocore STATIC runtime/machine.c runtime/cart.c runtime/video.c runtime/ym2610.c runtime/state.c runtime/load.c)
target_link_libraries(neogeocore PUBLIC neogeo_m68k neogeo_z80 neogeo_catalog)
if(FRONTEND)
    frontend_system(neogeo)
    target_link_libraries(neogeo_window PRIVATE neogeocore)
    target_link_libraries(neogeo_window INTERFACE "$<LINK_ONLY:neogeocore>")
endif()

add_executable(neogeo_rom_check tests/rom_check.c)
target_link_libraries(neogeo_rom_check PRIVATE neogeo_catalog)
add_executable(neogeo_headless tests/headless.c)
target_link_libraries(neogeo_headless PRIVATE neogeocore)

if(TESTS)
    add_executable(neogeo_machine_test tests/machine_test.c)
    target_link_libraries(neogeo_machine_test PRIVATE neogeocore)
    add_executable(neogeo_cart_test tests/cart_test.c)
    target_link_libraries(neogeo_cart_test PRIVATE neogeocore)
    add_executable(ym2610_test tests/ym2610_test.c)
    target_link_libraries(ym2610_test PRIVATE neogeocore)
endif()

add_executable(neogeorecomp recompile.c)
target_link_libraries(neogeorecomp PRIVATE core m68k_templates)

# NAME (the window) and NAME_headless: the set's fixed P ROM recompiled. With
# AUTO_HINTS a traced run (a coin at 20 seconds, then the attract and game
# play) adds the code the vectors do not lead to, and NAME.misses (written by
# the window on quitting) what play found since. With EMBED_ROM the window
# holds the set and plays without it. Needs the BIOS beside the set, with any
# parent zip: neogeo.zip, and aes.zip for the AES too; with only aes.zip the
# build runs and keeps the set as an AES (mode = aes).
function(neogeo_recompile name rom)
    get_filename_component(path "${rom}" ABSOLUTE BASE_DIR "${CMAKE_SOURCE_DIR}")
    get_filename_component(folder "${path}" DIRECTORY)
    get_filename_component(set_id "${path}" NAME_WE)
    set(code "${GEN_DIR}/${name}.p1")
    set(source "${GEN_DIR}/${name}_neogeo.c")
    set(frames 1)
    set(trace_env --unset=NEOGEO_EXECUTED --unset=NEOGEO_COIN)
    set(trace)
    if(AUTO_HINTS)
        set(frames ${AUTO_HINTS_FRAMES})
        set(trace "${GEN_DIR}/${name}.pcs")
        set(trace_env "NEOGEO_EXECUTED=${trace}" NEOGEO_COIN=1200)
    endif()
    set(embed_env --unset=NEOGEO_EMBED_OUTPUT)
    set(embedded)
    if(EMBED_ROM)
        set(embedded "${GEN_DIR}/${name}_neogeo_rom.c")
        set(embed_env "NEOGEO_EMBED_OUTPUT=${embedded}")
    endif()
    set(mode_env --unset=NEOGEO_MODE)
    if(NOT EXISTS "${folder}/neogeo.zip" AND EXISTS "${folder}/aes.zip")  # an AES-only folder: built for the AES
        set(mode_env NEOGEO_MODE=aes)
    endif()
    file(GLOB archives CONFIGURE_DEPENDS "${folder}/*.zip")
    add_custom_command(OUTPUT "${code}" ${trace} ${embedded}
        COMMAND ${CMAKE_COMMAND} -E env "NEOGEO_CODE=${code}" ${trace_env} ${embed_env} ${mode_env}
                --unset=NEOGEO_FRAME --unset=NEOGEO_PCM --unset=NEOGEO_YMLOG --unset=NEOGEO_RTC
                --unset=NEOGEO_STATE_AT
                $<TARGET_FILE:neogeo_headless> "${folder}" "${set_id}" ${frames}
        DEPENDS neogeo_headless "${path}" ${archives}
        VERBATIM)
    set(played "${CMAKE_BINARY_DIR}/${name}.misses")
    if(NOT EXISTS "${played}")
        file(TOUCH "${played}")
    endif()
    add_custom_command(OUTPUT "${source}"
        COMMAND ${CMAKE_COMMAND} -E env $<TARGET_FILE:neogeorecomp> "${code}" "${source}" ${trace} --misses "${played}"
        DEPENDS neogeorecomp "${code}" ${trace} "${played}"
        VERBATIM)
    add_library(${name}_neogeo_code STATIC "${source}" ${embedded})
    target_link_libraries(${name}_neogeo_code PUBLIC neogeocore)
    add_executable(${name}_headless "${CMAKE_SOURCE_DIR}/systems/neogeo/tests/headless.c")
    target_compile_definitions(${name}_headless PRIVATE NEOGEO_HAS_RECOMP)
    target_link_libraries(${name}_headless PRIVATE ${name}_neogeo_code)
    if(FRONTEND)
        frontend(${name} neogeo)
        target_compile_definitions(${name} PRIVATE NEOGEO_HAS_RECOMP $<$<BOOL:${EMBED_ROM}>:NEOGEO_EMBEDDED>)
        target_link_libraries(${name} PRIVATE ${name}_neogeo_code m68k_misses)
    endif()
endfunction()
