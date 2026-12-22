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
        sdl3/sdl3_touch.c
        sdl3/sdl3_touch.h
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
    # APK first-run DATA extract (Android body; stub elsewhere). Lives in
    # platform/sdl3 glue only — not under matching/reimpl game C trees.
    # See packaging/prepare-android-assets.sh and packaging/bundle-android.sh.
    target_sources(c2_platform PRIVATE
        sdl3/sdl3_android_data.c
        sdl3/sdl3_android_data.h
    )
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
        # The synthetic test map's perimeter woods, cliff and mountains (scripts/testdata/make_boot_data.py):
        # a gap-free wall, gameplay objects and the checkpoint gate inside it. Pure geometry, no game data.
        add_test(NAME testdata_boundary_tests
                 COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/../tests/testdata_boundary_tests.py")
        # The Blender-authored vehicle bodies in assets/vehicles/ (scripts/testdata/blender/build_vehicles.py):
        # crush vertex limit, collision box, clear of flaps/bumpers/panes, outward winding. Reads the committed
        # OBJ exports; Blender itself is not needed.
        add_test(NAME vehicle_asset_tests
                 COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_body_assets.py")
        # The synthetic vehicles' tuned handling (scripts/testdata/vehicles/handling.py, written by
        # tools/autotune_handling.py): every stem tuned, power at the red-line top speed, grip split, turning
        # circles, car-file plumbing and the tuner's telemetry metrics. The tuning itself needs the game.
        add_test(NAME vehicle_handling_tests
                 COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_handling.py")
        # Damage/camera/suspension playtest helpers (scripts/testdata/tools/playtest_damage.py):
        # telemetry summaries and the crash-grid rewrite. The live crash/ram/bumps runs need the game.
        add_test(NAME vehicle_playtest_damage_tests
                 COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_playtest_damage.py")
        # Android APK gameplay asset contract (LOADSCRN, manifest DATA/-only paths, host extract
        # simulation). No device/emulator/retail data; packaging/android/host-assets-smoke.sh covers
        # the slower full prepare-android-assets path.
        add_test(NAME android_apk_assets_tests
                 COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/../tests/android_apk_assets_tests.py")
        # Pointer globals re-declared as int in another file (64-bit truncation, e.g. gEffects_outlet).
        add_test(NAME extern_decl_tests
                 COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/../tests/extern_decl_tests.py")
        # Plain C99 `inline` in sources the matching build (Visual C++ 5) compiles too.
        add_test(NAME matching_inline_tests
                 COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/../tests/matching_inline_tests.py")
    endif()
    # Shared assertion helpers and runner for every c2_*_tests executable (tests/test_harness.h).
    add_library(c2_test_harness STATIC ../tests/test_harness.c)
    # c2_all_tests builds every suite: `cmake --build <dir> --target c2_all_tests && ctest --test-dir <dir>`.
    add_custom_target(c2_all_tests)

    # c2_add_test_suite(<name> [ASM <asm_*.c>...] [OPTIONAL_ASM <asm_*.c> <define>]... [MAP])
    #
    # Adds the c2_<name>_tests executable from tests/<name>_tests.c and registers it with CTest as <name>_tests.
    #   ASM           generated C-vs-asm bench sources that are committed (only active on _M_IX86 builds).
    #   OPTIONAL_ASM  pairs of a generated bench source and the define the suite tests for: these are generated
    #                 from the original executable by tests/regen_asm_*.sh and exist only on machines that have it,
    #                 so each is linked (and its define set) only when the file is present.
    #   MAP           also write an MSVC link map (used to locate the relocated asm jump tables).
    function(c2_add_test_suite NAME)
        cmake_parse_arguments(PARSE_ARGV 1 SUITE "MAP" "" "ASM;OPTIONAL_ASM")
        set(target c2_${NAME}_tests)
        list(TRANSFORM SUITE_ASM PREPEND ../tests/)
        add_executable(${target} ../tests/${NAME}_tests.c ${SUITE_ASM})
        while(SUITE_OPTIONAL_ASM)
            list(POP_FRONT SUITE_OPTIONAL_ASM asm_source asm_define)
            if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../tests/${asm_source}")
                target_sources(${target} PRIVATE ../tests/${asm_source})
                target_compile_definitions(${target} PRIVATE ${asm_define})
            endif()
        endwhile()
        target_link_libraries(${target} PRIVATE c2_test_harness c2_common BRender::BRender)
        if(MSVC AND SUITE_MAP)
            target_link_options(${target} PRIVATE "-MAP:$<TARGET_FILE_DIR:${target}>/${target}.map")
        endif()
        add_test(NAME ${NAME}_tests COMMAND ${target})
        add_dependencies(c2_all_tests ${target})
        set_property(GLOBAL APPEND PROPERTY C2_TEST_TARGETS ${target})
    endfunction()

    # One suite per subsystem; tests/README.md lists what each covers.
    c2_add_test_suite(physics MAP
        ASM asm_check_single_face.c asm_apply_impulse.c asm_rotate_object.c asm_friction.c asm_physics_leaves.c)
    c2_add_test_suite(collision ASM asm_collision.c asm_hull.c)
    c2_add_test_suite(damage MAP ASM asm_damage.c asm_damage_leaves.c)
    # The damage suite reads the crush tuning of the synthetic test data (the very file
    # scripts/testdata/make_boot_data.py splices into GENERAL.TXT) to pin down what it does to a car.
    target_compile_definitions(c2_damage_tests PRIVATE
        "C2_TEST_CRUSH_SETTINGS_FILE=\"${CMAKE_SOURCE_DIR}/scripts/testdata/crush_settings.txt\"")
    c2_add_test_suite(car)
    c2_add_test_suite(ai ASM asm_ai_leaves.c)
    c2_add_test_suite(pedestrn MAP ASM asm_pedestrn.c)
    c2_add_test_suite(powerup_spark ASM asm_powerups_spark.c)
    c2_add_test_suite(smash)
    c2_add_test_suite(world_fx OPTIONAL_ASM asm_wave4_f_elem.c C2_HAVE_ASM_WAVE4_F_ELEM)
    c2_add_test_suite(net OPTIONAL_ASM asm_net_leaves.c C2_HAVE_ASM_NET_LEAVES)
    c2_add_test_suite(replay)
    c2_add_test_suite(controls ASM asm_controls_leaves.c)
    c2_add_test_suite(hud ASM asm_hud_leaves.c)
    c2_add_test_suite(frontend)
    c2_add_test_suite(s3 OPTIONAL_ASM asm_wave4_f_s3.c C2_HAVE_ASM_WAVE4_F_S3)
    c2_add_test_suite(math_util ASM asm_trig.c asm_brender_math.c
        OPTIONAL_ASM asm_utility_leaves.c C2_HAVE_ASM_UTILITY_LEAVES asm_wave4_f_math.c C2_HAVE_ASM_WAVE4_F_MATH)
    c2_add_test_suite(brender_v1db ASM asm_brender_v1db.c)
    target_link_libraries(c2_brender_v1db_tests PRIVATE BRender::DDI)
    c2_add_test_suite(layout)
    c2_add_test_suite(loading ASM asm_loading_leaves.c)
    c2_add_test_suite(movie)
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
    get_property(c2_test_targets GLOBAL PROPERTY C2_TEST_TARGETS)
    foreach(c2_test_target IN LISTS c2_test_targets)
        target_link_options(${c2_test_target} PRIVATE
            "-Wl,--wrap=fopen" "-Wl,--wrap=open" "-Wl,--wrap=open64")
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
