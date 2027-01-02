# What the game needs on a Nintendo 3DS. The port asks for it through src/port/sdl3/host.h, touch.h and sdl3_hwrend.h.
# packaging/3ds turns the result into a program for the console.
#
# These files are part of c2_platform, because that is where they are called from.
target_sources(c2_platform PRIVATE
    console.c
    controls.c
    file_index.c
    host.c
    hwrend.c
    libc.c
    race_panel.c
    second_screen.c
    # Which part of the screen a race and a menu fill is the same question as on a computer.
    ../port/render/glrend/display_layout.c
)
target_include_directories(c2_platform PRIVATE "${PROJECT_SOURCE_DIR}/src/port/render/glrend/include")
target_link_libraries(c2_platform PRIVATE BRender::Drivers::C3DREND)
# See libc.c.
target_link_options(c2_platform INTERFACE "-Wl,--wrap=fopen,--wrap=fseek,--wrap=stat,--wrap=mkdir,--wrap=rename,--wrap=chdir")
