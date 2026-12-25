# What the BRender of 1998 does not tell a renderer about a scene. Part of every build except the exact one.
add_library(c2_render_scene STATIC
    scene.c
    scene.h
)
target_include_directories(c2_render_scene PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(c2_render_scene PUBLIC brender-static PRIVATE BRender::DDI)

# BRender calls the functions that scene.c defines, and those call BRender.
target_link_libraries(brender-static PRIVATE c2_render_scene)
