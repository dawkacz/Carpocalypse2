# BRender hardware drivers of the port. Both compile the shared sources in commonrend/.

# Root of the original BRender tree, whose private headers the drivers use.
set(BRENDER_DIR "${CMAKE_SOURCE_DIR}/src/original/brender")

add_subdirectory(scene)
add_subdirectory(glrend)
if(CARPOCALYPSE2_PLATFORM_SDL3)
    add_subdirectory(sdl3gpurend)
endif()
