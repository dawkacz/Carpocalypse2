# Headers shared by the game, BRender, S3 and the platform code.
add_library(carpocalypse2_headers INTERFACE)
target_include_directories(carpocalypse2_headers INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
)

add_library(c2_hooks STATIC
    c2_hooks.c
    c2_hooks.h
)

target_include_directories(c2_hooks
    INTERFACE
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
)
