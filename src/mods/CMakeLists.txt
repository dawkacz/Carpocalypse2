# Changes we chose to make to the game, one directory each. Built only with CARPOCALYPSE2_MODS.
#
# A mod attaches to the game through src/overrides.h: it defines a function of the game and can call the original one
# as <name>__original. Only mods and their tests see these headers; src/original never includes them.
add_library(c2_mods STATIC
    attach.c
    devtools/collision_debug.c
    devtools/collision_debug.h
    devtools/testdrive.c
    devtools/testdrive.h
    eye_adaptation/eye_adaptation.c
    eye_adaptation/eye_adaptation.h
    lights/lights.c
    lights/lights.h
    mods.c
    mods.h
)
# "sdl3/gpu_options.h" is in src/port
target_include_directories(c2_mods PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_SOURCE_DIR}/src/port")
target_link_libraries(c2_mods PUBLIC c2_common)

# The game calls the functions that the mods define, and the mods call the game.
target_link_libraries(c2_common PRIVATE c2_mods)
target_compile_definitions(c2_common PUBLIC C2_MODS)
