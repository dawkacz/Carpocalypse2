add_library(c2_platform STATIC
    platform.h
    carpocalypse2_logging.c
)

add_library(c2_platform_brender STATIC
    platform.h
)

if(CARPOCALYPSE2_PLATFORM_WIN32)
    target_sources(c2_platform_brender PRIVATE
        win32/win32_br_platform.c
    )
    target_sources(c2_platform PRIVATE
        win32/win32_ssdx.c
        win32/win32_ssdx.h
        win32/win32_sound.c
        win32/win32_sound.h
        win32/win32_dinput.c
        win32/win32_dinput.h
        win32/win32_pdinput.c
        win32/win32_windows.c
        win32/win32_windows.h
        win32/win32.c
        win32/win32.h
        win32/win32net.c
        win32/win32net.h
        win32/winmain.c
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
        sdl3/sdl3_br_platform.c
        sdl3/sdl3_br_platform.h
    )
    target_link_libraries(c2_platform_brender PRIVATE SDL3::SDL3)
    target_sources(c2_platform PRIVATE
        sdl3/sdl3.c
        sdl3/sdl3.h
        sdl3/sdl3_hwrend.c
        sdl3/sdl3_hwrend.h
        sdl3/sdl3_input.c
        sdl3/sdl3_input.h
        sdl3/sdl3_audio.c
        sdl3/sdl3_net.c
        sdl3/sdl3_net.h
        sdl3/sdl3_plib.c
        sdl3/sdl3_rend.c
        sdl3/sdl3_ssdx.c
        sdl3/sdl3_ssdx.h
    )
    target_link_libraries(c2_platform PRIVATE SDL3::SDL3)
    if(NOT CARPOCALYPSE2_MATCHING)
        # BRender hardware drivers for the retail 3dfx path. sdl3gpurend is the
        # default; glrend is opt-in with C2_RENDERER=gl. Both share
        # drivers/commonrend.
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
    if(UNIX)
        # Case-insensitive file name resolution (see sdl3/sdl3_casefix.c).
        # macOS gets the resolver too: its case-sensitive volumes need it even
        # though Apple's linker cannot interpose fopen()/open().
        target_sources(c2_platform PRIVATE sdl3/sdl3_casefix.c)
    endif()
else()
    message(FATAL_ERROR "Unsupported platform")
endif()

if(CARPOCALYPSE2_PLATFORM_SDL3)
    find_package(SDL3 REQUIRED CONFIG)
endif()

target_include_directories(c2_platform
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
)
target_link_libraries(c2_platform
    PUBLIC
        BRender::Headers
        c2_common
        c2_hooks
)
target_include_directories(c2_platform_brender
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
)
target_link_libraries(c2_platform_brender
    PUBLIC
        BRender::Headers
        c2_hooks
)

if(ANDROID)
    # Android has no exec() entry point for this binary: an activity is
    # launched from Java by SDL's SDLActivity, which dlopens a shared library
    # and calls the SDL_main that SDL_main.h exports here. An executable would
    # not link (no main) and could not be loaded even if it did, so the game
    # is the library in this configuration.
    #
    # scripts/packaging/bundle-android.sh renames the result to libmain.so --
    # SDLActivity.getLibraries() loads {"SDL3", "main"} -- and assembles the
    # APK from packaging/android/AndroidManifest.xml plus SDL's Java sources.
    # The output directory matches where CMAKE_RUNTIME_OUTPUT_DIRECTORY puts
    # the executables (the build root), so the bundler finds
    # build/libcarpocalypse2.so without searching the tree for it.
    add_library(carpocalypse2 SHARED
        $<TARGET_OBJECTS:c2_common>
        $<TARGET_OBJECTS:c2_platform>
        sdl3/main.c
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
        target_sources(carpocalypse2 PRIVATE sdl3/main.c)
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

if(NOT CARPOCALYPSE2_MATCHING)
    enable_testing()
    # Regression tests for the C-vs-asm bench generator (entry-thunk calling convention, harvest checks).
    # Plain Python 3, no game data or compiler involved; skipped where there is no interpreter.
    find_package(Python3 COMPONENTS Interpreter QUIET)
    if(Python3_Interpreter_FOUND)
        add_test(NAME asm_extract_tests
                 COMMAND ${Python3_EXECUTABLE} -W ignore "${CMAKE_CURRENT_SOURCE_DIR}/../tests/asm_extract_tests.py")
    endif()
    add_executable(c2_element_tests ../tests/element_tests.c)
    # network.c leaf benches: asm_net_leaves.c is generated from the original exe (regen_asm_net_leaves.sh) and only
    # exists on machines that have it.
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../tests/asm_net_leaves.c")
        target_sources(c2_element_tests PRIVATE ../tests/asm_net_leaves.c)
        target_compile_definitions(c2_element_tests PRIVATE C2_HAVE_ASM_NET_LEAVES)
    endif()
    # WS-P3-F Batch 1 common/S3 leaf benches (regen_asm_wave4_f.sh).
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../tests/asm_wave4_f_elem.c")
        target_sources(c2_element_tests PRIVATE ../tests/asm_wave4_f_elem.c)
        target_compile_definitions(c2_element_tests PRIVATE C2_HAVE_ASM_WAVE4_F_ELEM)
    endif()
    target_link_libraries(c2_element_tests PRIVATE c2_common BRender::BRender)
    add_test(NAME element_tests COMMAND c2_element_tests)
    # WS-P3-F Batch 2 S3/audio leaf tests; asm_wave4_f_s3.c comes from regen_asm_wave4_f_batch2.sh and only exists
    # on machines that have the original exe.
    add_executable(c2_s3_tests ../tests/s3_tests.c)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../tests/asm_wave4_f_s3.c")
        target_sources(c2_s3_tests PRIVATE ../tests/asm_wave4_f_s3.c)
        target_compile_definitions(c2_s3_tests PRIVATE C2_HAVE_ASM_WAVE4_F_S3)
    endif()
    target_link_libraries(c2_s3_tests PRIVATE c2_common BRender::BRender)
    add_test(NAME s3_tests COMMAND c2_s3_tests)
    add_executable(c2_physics_tests ../tests/physics_tests.c ../tests/asm_check_single_face.c ../tests/asm_apply_impulse.c ../tests/asm_rotate_object.c ../tests/asm_friction.c ../tests/asm_physics_leaves.c)
    target_link_libraries(c2_physics_tests PRIVATE c2_common BRender::BRender)
    if(MSVC)
        target_link_options(c2_physics_tests PRIVATE "-MAP:$<TARGET_FILE_DIR:c2_physics_tests>/c2_physics_tests.map")
    endif()
    add_test(NAME physics_tests COMMAND c2_physics_tests)
    # car damage: C ports vs the original asm (asm_damage.c from tests/regen_asm_damage.sh)
    add_executable(c2_damage_tests ../tests/damage_tests.c ../tests/asm_damage.c ../tests/asm_damage_leaves.c)
    target_link_libraries(c2_damage_tests PRIVATE c2_common BRender::BRender)
    if(MSVC)
        target_link_options(c2_damage_tests PRIVATE "-MAP:$<TARGET_FILE_DIR:c2_damage_tests>/c2_damage_tests.map")
    endif()
    add_test(NAME damage_tests COMMAND c2_damage_tests)
    add_executable(c2_collision_tests ../tests/collision_tests.c ../tests/asm_collision.c ../tests/asm_hull.c)
    target_link_libraries(c2_collision_tests PRIVATE c2_common BRender::BRender)
    add_test(NAME collision_tests COMMAND c2_collision_tests)
    # asm_brender_math.c: BRender core math leaves vs the original asm (tests/regen_asm_brender_math.sh)
    add_executable(c2_math_util_tests ../tests/math_util_tests.c ../tests/asm_trig.c ../tests/asm_brender_math.c)
    # utility.c leaf benches: asm_utility_leaves.c is generated from the original exe (regen_asm_utility_leaves.sh)
    # and only exists on machines that have it.
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../tests/asm_utility_leaves.c")
        target_sources(c2_math_util_tests PRIVATE ../tests/asm_utility_leaves.c)
        target_compile_definitions(c2_math_util_tests PRIVATE C2_HAVE_ASM_UTILITY_LEAVES)
    endif()
    # WS-P3-F Batch 1 BRender math leaf benches (regen_asm_wave4_f.sh).
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../tests/asm_wave4_f_math.c")
        target_sources(c2_math_util_tests PRIVATE ../tests/asm_wave4_f_math.c)
        target_compile_definitions(c2_math_util_tests PRIVATE C2_HAVE_ASM_WAVE4_F_MATH)
    endif()
    target_link_libraries(c2_math_util_tests PRIVATE c2_common BRender::BRender)
    add_test(NAME math_util_tests COMMAND c2_math_util_tests)
    add_executable(c2_car_tests ../tests/car_tests.c)
    target_link_libraries(c2_car_tests PRIVATE c2_common BRender::BRender)
    add_test(NAME car_tests COMMAND c2_car_tests)
    add_executable(c2_gameplay_tests ../tests/gameplay_tests.c)
    target_link_libraries(c2_gameplay_tests PRIVATE c2_common BRender::BRender)
    add_test(NAME gameplay_tests COMMAND c2_gameplay_tests)
    # pedestrn.c: C ports vs the original asm (asm_pedestrn.c from tests/regen_asm_pedestrn.sh) plus
    # portable 64-bit behaviour tests
    add_executable(c2_pedestrn_tests ../tests/pedestrn_tests.c ../tests/asm_pedestrn.c)
    target_link_libraries(c2_pedestrn_tests PRIVATE c2_common BRender::BRender)
    if(MSVC)
        target_link_options(c2_pedestrn_tests PRIVATE "-MAP:$<TARGET_FILE_DIR:c2_pedestrn_tests>/c2_pedestrn_tests.map")
    endif()
    add_test(NAME pedestrn_tests COMMAND c2_pedestrn_tests)
    # opponent AI / drone leaves: C ports vs the original asm (asm_ai_leaves.c from tests/regen_asm_ai_leaves.sh)
    add_executable(c2_ai_tests ../tests/ai_tests.c ../tests/asm_ai_leaves.c)
    target_link_libraries(c2_ai_tests PRIVATE c2_common BRender::BRender)
    add_test(NAME ai_tests COMMAND c2_ai_tests)
    # powerups / spark leaves: C ports vs the original asm (asm_powerups_spark.c from tests/regen_asm_powerups_spark.sh)
    add_executable(c2_powerup_spark_tests ../tests/powerup_spark_tests.c ../tests/asm_powerups_spark.c)
    target_link_libraries(c2_powerup_spark_tests PRIVATE c2_common BRender::BRender)
    add_test(NAME powerup_spark_tests COMMAND c2_powerup_spark_tests)
    # Wave 4 Batch 2: world / oil / FX leaves (oil.c, world*.c, depth.c, skidmark.c, lighting.c, ...)
    add_executable(c2_world_fx_tests ../tests/world_fx_tests.c)
    target_link_libraries(c2_world_fx_tests PRIVATE c2_common BRender::BRender)
    add_test(NAME world_fx_tests COMMAND c2_world_fx_tests)
endif()
if(CARPOCALYPSE2_PLATFORM_SDL3 AND UNIX AND NOT APPLE)
    # Interpose fopen() with a case-insensitive resolver; the game requests its
    # data files in Windows-style casing (see sdl3/sdl3_casefix.c). That file
    # compiles its __wrap_* half only where CARPOCALYPSE2_CASEFIX_WRAP is set,
    # since Apple's linker has no --wrap (macOS gets the resolver only).
    target_compile_definitions(c2_platform PRIVATE CARPOCALYPSE2_CASEFIX_WRAP)
    target_link_options(carpocalypse2 PRIVATE "-Wl,--wrap=fopen")
    # The S3 sound layer opens data files with open()/open64() rather than
    # fopen(), so route those through the same case-insensitive resolver too.
    target_link_options(carpocalypse2 PRIVATE "-Wl,--wrap=open" "-Wl,--wrap=open64")
    # The test executables pull in c2_platform's sdl3_casefix.c through
    # c2_common, so their __wrap_* symbols need the matching --wrap flags to
    # resolve __real_fopen/__real_open or the link fails on Linux.
    foreach(c2_test_target
            c2_element_tests c2_physics_tests c2_damage_tests c2_collision_tests
            c2_math_util_tests c2_car_tests c2_gameplay_tests c2_pedestrn_tests
            c2_ai_tests c2_powerup_spark_tests c2_world_fx_tests c2_s3_tests)
        if(TARGET ${c2_test_target})
            target_link_options(${c2_test_target} PRIVATE
                "-Wl,--wrap=fopen" "-Wl,--wrap=open" "-Wl,--wrap=open64")
        endif()
    endforeach()
endif()
if(CARPOCALYPSE2_MATCHING)
    add_dependencies(carpocalypse2 brender_driver_d3d)

    set(CMAKE_C_FLAGS "/W3 /GX /DWIN32 /D_WINDOWS")
    set(CMAKE_C_FLAGS_DEBUG "/Gm /Od /D_DEBUG /MLd")
    set(CMAKE_C_FLAGS_RELEASE "/O0 /DNDEBUG /ML")
    set(CMAKE_C_FLAGS_RELWITHDEBINFO "/DNDEBUG /ML")
    set(CMAKE_C_FLAGS_MINSIZEREL "/DNDEBUG /ML")

    # No optimizations for win32/win32_sound.c
    set_property(SOURCE
        "${CMAKE_CURRENT_SOURCE_DIR}/win32/win32_dinput.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/win32/win32_pdinput.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/win32/win32_ssdx.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/win32/win32.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/win32/win32net.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/win32/winmain.c"
        APPEND PROPERTY COMPILE_OPTIONS "-O2;-Ob2")
endif()
