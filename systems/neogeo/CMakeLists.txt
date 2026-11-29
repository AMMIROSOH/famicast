add_library(neogeo_catalog STATIC runtime/games.c)
target_include_directories(neogeo_catalog PUBLIC runtime)
target_link_libraries(neogeo_catalog PUBLIC core)

add_executable(neogeo_rom_check tests/rom_check.c)
target_link_libraries(neogeo_rom_check PRIVATE neogeo_catalog)
