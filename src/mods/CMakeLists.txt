# Changes we chose to make to the game, one directory each. Built only with CARPOCALYPSE2_MODS; with
# CARPOCALYPSE2_DEVTOOLS, the developer tools alone.
#
# A mod attaches to the game through src/overrides.h: it defines a function of the game and can call the original one
# as <name>__original. Only mods and their tests see these headers; src/original never includes them.
add_library(c2_mods STATIC
    devtools/collision_debug.c
    devtools/collision_debug.h
    devtools/fixed_clock.c
    devtools/fixed_clock.h
    devtools/object_log.c
    devtools/object_log.h
    devtools/race_start.c
    devtools/race_start.h
    devtools/testdrive.c
    devtools/testdrive.h
)
if(CARPOCALYPSE2_MODS)
    target_sources(c2_mods PRIVATE
        attach.c
        draw_distance/draw_distance.c
        draw_distance/draw_distance.h
        eye_adaptation/eye_adaptation.c
        eye_adaptation/eye_adaptation.h
        lights/lights.c
        lights/lights.h
        mods.c
        mods.h
        smooth_fonts/smooth_fonts.c
        sun_shadows/sun_shadows.c
        sun_shadows/sun_shadows.h
        widescreen/widescreen.c
        widescreen/widescreen.h
    )
    target_compile_definitions(c2_common PUBLIC C2_MODS)
endif()
# "sdl3/gpu_options.h" is in src/port
target_include_directories(c2_mods PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_SOURCE_DIR}/src/port")
target_link_libraries(c2_mods PUBLIC c2_common)

# The game calls the functions that the mods define, and the mods call the game.
target_link_libraries(c2_common PRIVATE c2_mods)
# The game's libraries need each other in a circle, and GNU ld reads each one only as often as it is named. Twice is not
# enough for a program that enters the circle through the mods, like the small test suites.
set_property(TARGET c2_common PROPERTY LINK_INTERFACE_MULTIPLICITY 3)
target_compile_definitions(c2_common PUBLIC C2_DEVTOOLS)

# This one is called by BRender, which also goes into programs without the game.
add_library(c2_steady_order STATIC
    devtools/steady_order.c
    devtools/steady_order.h
)
target_include_directories(c2_steady_order PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(c2_steady_order PUBLIC brender-static PRIVATE BRender::DDI)
target_link_libraries(brender-static PRIVATE c2_steady_order)
target_compile_definitions(brender-static PUBLIC C2_DEVTOOLS)
target_link_libraries(c2_mods PRIVATE c2_steady_order)
