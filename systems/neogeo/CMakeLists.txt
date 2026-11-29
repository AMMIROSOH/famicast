m68k_library(neogeo_m68k neogeo_)
z80_library(neogeo_z80 neogeo_)
add_library(neogeo_catalog STATIC runtime/detect.c runtime/games.c)
target_include_directories(neogeo_catalog PUBLIC runtime)
target_link_libraries(neogeo_catalog PUBLIC core)
add_library(neogeocore STATIC runtime/machine.c runtime/cart.c runtime/video.c runtime/ym2610.c runtime/state.c)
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

add_executable(neogeo_recompile recompile.c)
target_link_libraries(neogeo_recompile PRIVATE core m68k_templates)

# NAME_headless: neogeo_headless with the set's fixed P ROM recompiled. With
# AUTO_HINTS a traced run (a coin at 20 seconds, then the attract and game
# play) adds the code the vectors do not lead to. Needs the BIOS (neogeo.zip)
# and any parent zip beside the set.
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
    file(GLOB archives CONFIGURE_DEPENDS "${folder}/*.zip")
    add_custom_command(OUTPUT "${code}" ${trace}
        COMMAND ${CMAKE_COMMAND} -E env "NEOGEO_CODE=${code}" ${trace_env}
                --unset=NEOGEO_FRAME --unset=NEOGEO_PCM --unset=NEOGEO_YMLOG --unset=NEOGEO_RTC
                $<TARGET_FILE:neogeo_headless> "${folder}" "${set_id}" ${frames}
        DEPENDS neogeo_headless "${path}" ${archives}
        VERBATIM)
    add_custom_command(OUTPUT "${source}"
        COMMAND ${CMAKE_COMMAND} -E env $<TARGET_FILE:neogeo_recompile> "${code}" "${source}" ${trace}
        DEPENDS neogeo_recompile "${code}" ${trace}
        VERBATIM)
    add_library(${name}_neogeo_code STATIC "${source}")
    target_link_libraries(${name}_neogeo_code PUBLIC neogeocore)
    add_executable(${name}_headless "${CMAKE_SOURCE_DIR}/systems/neogeo/tests/headless.c")
    target_compile_definitions(${name}_headless PRIVATE NEOGEO_HAS_RECOMP)
    target_link_libraries(${name}_headless PRIVATE ${name}_neogeo_code)
endfunction()
