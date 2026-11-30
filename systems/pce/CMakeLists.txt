# PC Engine / TurboGrafx-16 (#69): opt-in (SYSTEMS=pce) until its release
# phase. The machine (runtime/) on the HuC6280 (cpu/huc6280).
add_library(pcecore STATIC runtime/pce.c runtime/video.c)
target_include_directories(pcecore PUBLIC runtime)
target_link_libraries(pcecore PUBLIC huc6280 core)

add_executable(pce_headless tests/headless.c)
target_link_libraries(pce_headless PRIVATE pcecore)

if(TESTS)
    add_executable(pce_machine_test tests/machine_test.c)
    target_link_libraries(pce_machine_test PRIVATE pcecore)
    add_test(NAME pce_machine COMMAND pce_machine_test)
endif()
