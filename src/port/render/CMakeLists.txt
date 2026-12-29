# BRender hardware drivers of the port. Both compile the shared sources in commonrend/.

# Root of the original BRender tree, whose private headers the drivers use.
set(BRENDER_DIR "${CMAKE_SOURCE_DIR}/src/original/brender")

add_subdirectory(scene)
if(NINTENDO_3DS)
    # The console has one graphics chip, with an interface of its own.
    add_subdirectory(c3drend)
    return()
endif()
add_subdirectory(glrend)
if(CARPOCALYPSE2_PLATFORM_SDL3)
    add_subdirectory(sdl3gpurend)
endif()
