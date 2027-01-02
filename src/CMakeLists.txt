# Joins the source layers: original/ is the 1998 game, port/ is what runs it on
# today's machines, mods/ is what we changed on purpose, android/ is what makes
# it an Android app. The rule is that original/ never includes from the others:
# it reaches the platform through original/include/platform.h, and mods and the
# port's own replacements attach through overrides.h. port/ does not name
# Android either: it asks through port/sdl3/host.h and touch.h.
# See docs/source-layout-plan.md.

# The exact build includes the original assembly from src/original/asm/<source without .c>/ in the C sources.
# Visual C++ 5 cannot report the files it includes, so name them here: otherwise editing one does not recompile
# the source. Call it in the directory that creates the target, after all sources are added.
function(c2_include_original_asm target)
    if(NOT CARPOCALYPSE2_MATCHING)
        return()
    endif()
    set(original "${PROJECT_SOURCE_DIR}/src/original")
    target_include_directories(${target} PRIVATE "${original}")
    get_target_property(sources ${target} SOURCES)
    list(FILTER sources INCLUDE REGEX "\\.c$")
    foreach(source IN LISTS sources)
        get_filename_component(path "${source}" ABSOLUTE)
        file(RELATIVE_PATH inside "${original}" "${path}")
        string(REGEX REPLACE "\\.c$" "" inside "${inside}")
        file(GLOB asm_files CONFIGURE_DEPENDS "${original}/asm/${inside}/*.c")
        if(asm_files)
            set_property(SOURCE "${source}" APPEND PROPERTY OBJECT_DEPENDS "${asm_files}")
        endif()
    endforeach()
endfunction()

add_subdirectory(original/brender)
if(NOT CARPOCALYPSE2_MATCHING)
    add_subdirectory(port/render)
endif()

# After the BRender directories on purpose: BRender has its own switch
# (BRENDER_FIX_BUGS), and its loader.c behaves differently with this one set.
if(CARPOCALYPSE2_FIX_BUGS)
    add_definitions(-DCARPOCALYPSE2_FIX_BUGS)
endif()

add_subdirectory(original/include)
add_subdirectory(original/game)
add_subdirectory(original/s3)
if(NOT CARPOCALYPSE2_MATCHING)
    add_subdirectory(port/files)
    add_subdirectory(port/fonts)
    add_subdirectory(port/movie)
    add_subdirectory(port/network)
    add_subdirectory(port/speed)
    add_subdirectory(port/winapi)
endif()
if(CARPOCALYPSE2_LAUNCHER)
    add_subdirectory(port/launcher)
endif()
if(CARPOCALYPSE2_MODS OR CARPOCALYPSE2_DEVTOOLS)
    add_subdirectory(mods)
endif()

# The platform layer behind platform.h: the original Win32 code or the SDL3 port.
add_library(c2_platform STATIC
    original/include/platform.h
    original/include/carpocalypse2_logging.c
)

add_library(c2_platform_brender STATIC
    original/include/platform.h
)

if(CARPOCALYPSE2_PLATFORM_WIN32)
    target_sources(c2_platform_brender PRIVATE
        original/win32/win32_br_platform.c
    )
    target_sources(c2_platform PRIVATE
        original/win32/win32_ssdx.c
        original/win32/win32_ssdx.h
        original/win32/win32_sound.c
        original/win32/win32_sound.h
        original/win32/win32_dinput.c
        original/win32/win32_dinput.h
        original/win32/win32_pdinput.c
        original/win32/win32_windows.c
        original/win32/win32_windows.h
        original/win32/win32.c
        original/win32/win32.h
        original/win32/win32net.c
        original/win32/win32net.h
        original/win32/winmain.c
    )
    target_compile_definitions(c2_platform
        PUBLIC
            DIRECTINPUT_VERSION=0x0500
            DIRECTSOUND_VERSION=0x0500
    )
    find_library(DSOUND_LIBRARY NAMES dsound)
    find_library(WINMM_LIBRARY NAMES winmm)
    find_library(WS2_32_LIBRARY NAMES wsock32)
    option(SOUND_ENABLED "Enable sound with DirectSound" ON)
    target_link_libraries(c2_platform
        PRIVATE
            DirectX::dinput
            DirectX::dxguid
            winmm
            wsock32
            IForce2::IForce2
    )
    if(SOUND_ENABLED)
        target_link_libraries(c2_platform PRIVATE dsound)
        target_compile_definitions(c2_platform PRIVATE DSOUND_ENABLED)
    endif()
elseif(CARPOCALYPSE2_PLATFORM_SDL3)
    target_sources(c2_platform_brender PRIVATE
        port/sdl3/sdl3_br_platform.c
        port/sdl3/sdl3_br_platform.h
    )
    target_link_libraries(c2_platform_brender PRIVATE SDL3::SDL3)
    target_sources(c2_platform PRIVATE
        port/sdl3/sdl3.c
        port/sdl3/sdl3.h
        port/sdl3/display_settings.h
        port/sdl3/force_feedback.c
        port/sdl3/host.h
        port/sdl3/joysticks.c
        port/sdl3/joysticks.h
        port/sdl3/second_screen_hud.c
        port/sdl3/second_screen_hud.h
        port/sdl3/sdl3_hwrend.h
        port/sdl3/sdl3_input.c
        port/sdl3/sdl3_input.h
        port/sdl3/sdl3_audio.c
        port/sdl3/sdl3_net.c
        port/sdl3/sdl3_net.h
        port/sdl3/sdl3_plib.c
        port/sdl3/sdl3_rend.c
        port/sdl3/sdl3_ssdx.c
        port/sdl3/sdl3_ssdx.h
        port/sdl3/touch.h
    )
    # "sdl3/host.h" and "render/glrend/include/brgl_display.h" are in port
    target_include_directories(c2_platform PRIVATE port)
    if(NINTENDO_3DS)
        # Answers port/sdl3/host.h, touch.h and sdl3_hwrend.h.
        add_subdirectory(n3ds)
    else()
        target_sources(c2_platform PRIVATE port/sdl3/sdl3_hwrend.c)
        # One file answers port/sdl3/host.h: this one, or android/host.c.
        if(NOT ANDROID)
            target_sources(c2_platform PRIVATE port/sdl3/host_desktop.c)
        endif()
        add_subdirectory(android)
    endif()
    target_link_libraries(c2_platform PRIVATE SDL3::SDL3)
    if(NOT CARPOCALYPSE2_MATCHING AND NOT NINTENDO_3DS)
        # BRender hardware drivers for the retail 3dfx path. sdl3gpurend is the
        # default; glrend is opt-in with C2_RENDERER=gl. Both share
        # render/commonrend.
        target_link_libraries(c2_platform PRIVATE
            BRender::Drivers::SDL3GPUREND
            BRender::Drivers::GLRend
        )
    endif()
    if(WIN32)
        target_link_libraries(c2_platform PRIVATE ws2_32)
    endif()
    # sdl3_rend.c uses BRender DDI internals (core headers)
    target_link_libraries(c2_platform PRIVATE BRender::ddi)
    if(UNIX OR NINTENDO_3DS)
        # Case-insensitive file name resolution (see port/sdl3/sdl3_casefix.c).
        # macOS gets the resolver too: its case-sensitive volumes need it even
        # though Apple's linker cannot interpose fopen()/open(). There
        # port/files/any_case.c looks for the files that the game opens.
        target_sources(c2_platform PRIVATE port/sdl3/sdl3_casefix.c port/sdl3/sdl3_casefix.h)
    endif()
else()
    message(FATAL_ERROR "Unsupported platform")
endif()

if(CARPOCALYPSE2_PLATFORM_SDL3)
    find_package(SDL3 REQUIRED CONFIG)
endif()

if(CARPOCALYPSE2_PLATFORM_WIN32)
    # c2_dinput.h includes "win32/win32_dinput.h".
    target_include_directories(c2_platform
        PUBLIC
            "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/original>"
    )
endif()
target_link_libraries(c2_platform
    PUBLIC
        BRender::Headers
        c2_common
        c2_hooks
)
target_link_libraries(c2_platform_brender
    PUBLIC
        BRender::Headers
        c2_hooks
)

c2_include_original_asm(c2_platform)
c2_include_original_asm(c2_platform_brender)

if(ANDROID)
    # Android has no exec() entry point for this binary: an activity is
    # launched from Java by SDL's SDLActivity, which dlopens a shared library
    # and calls the SDL_main that SDL_main.h exports here. An executable would
    # not link (no main) and could not be loaded even if it did, so the game
    # is the library in this configuration.
    #
    # packaging/bundle-android.sh renames the result to libmain.so --
    # SDLActivity.getLibraries() loads {"SDL3", "main"} -- and assembles the
    # APK from packaging/android/AndroidManifest.xml plus SDL's Java sources.
    # The output directory matches where CMAKE_RUNTIME_OUTPUT_DIRECTORY puts
    # the executables (the build root), so the bundler finds
    # build/libcarpocalypse2.so without searching the tree for it.
    add_library(carpocalypse2 SHARED
        $<TARGET_OBJECTS:c2_common>
        $<TARGET_OBJECTS:c2_platform>
        port/sdl3/main.c
    )
    set_target_properties(carpocalypse2 PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}"
    )
    target_link_libraries(carpocalypse2 PRIVATE SDL3::SDL3)
else()
    add_executable(carpocalypse2 WIN32
        $<TARGET_OBJECTS:c2_common>
        $<TARGET_OBJECTS:c2_platform>
    )
    if(CARPOCALYPSE2_PLATFORM_SDL3)
        target_sources(carpocalypse2 PRIVATE port/sdl3/main.c)
        target_link_libraries(carpocalypse2 PRIVATE SDL3::SDL3)
    endif()
endif()
target_link_libraries(carpocalypse2 PRIVATE
    BRender::BRender
    c2_common
    c2_platform
)
if(MSVC)
    target_link_options(carpocalypse2 PRIVATE "-MAP:$<TARGET_FILE_DIR:carpocalypse2>/$<TARGET_FILE_BASE_NAME:carpocalypse2>.map")
endif()

if(CARPOCALYPSE2_PLATFORM_SDL3 AND UNIX AND NOT APPLE)
    # Interpose fopen() with a case-insensitive resolver; the game requests its
    # data files in Windows-style casing (see port/sdl3/sdl3_casefix.c). That file
    # compiles its __wrap_* half only where CARPOCALYPSE2_CASEFIX_WRAP is set,
    # since Apple's linker has no --wrap (macOS gets the resolver only).
    target_compile_definitions(c2_platform PRIVATE CARPOCALYPSE2_CASEFIX_WRAP)
    target_link_options(carpocalypse2 PRIVATE "-Wl,--wrap=fopen")
    # The S3 sound layer opens data files with open()/open64() rather than
    # fopen(), so route those through the same case-insensitive resolver too.
    target_link_options(carpocalypse2 PRIVATE "-Wl,--wrap=open" "-Wl,--wrap=open64")
endif()
if(CARPOCALYPSE2_MATCHING)
    add_dependencies(carpocalypse2 brender_driver_d3d)

    set(CMAKE_C_FLAGS "/W3 /GX /DWIN32 /D_WINDOWS")
    set(CMAKE_C_FLAGS_DEBUG "/Gm /Od /D_DEBUG /MLd")
    set(CMAKE_C_FLAGS_RELEASE "/O0 /DNDEBUG /ML")
    set(CMAKE_C_FLAGS_RELWITHDEBINFO "/DNDEBUG /ML")
    set(CMAKE_C_FLAGS_MINSIZEREL "/DNDEBUG /ML")

    # No optimizations for original/win32/win32_sound.c
    set_property(SOURCE
        "${CMAKE_CURRENT_SOURCE_DIR}/original/win32/win32_dinput.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/original/win32/win32_pdinput.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/original/win32/win32_ssdx.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/original/win32/win32.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/original/win32/win32net.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/original/win32/winmain.c"
        APPEND PROPERTY COMPILE_OPTIONS "-O2;-Ob2")
endif()
