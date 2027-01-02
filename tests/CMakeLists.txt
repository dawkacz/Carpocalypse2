# The regression suites and script checks run by ctest. Not part of the exact build. README.md lists the suites.

if(CARPOCALYPSE2_FIX_BUGS)
    add_definitions(-DCARPOCALYPSE2_FIX_BUGS)
endif()

# Regression tests for the C-vs-asm bench generator (entry-thunk calling convention, harvest checks).
# Plain Python 3, no game data or compiler involved; skipped where there is no interpreter.
find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_Interpreter_FOUND)
    add_test(NAME asm_extract_tests
             COMMAND ${Python3_EXECUTABLE} -W ignore "${CMAKE_CURRENT_SOURCE_DIR}/asm_extract_tests.py")
    # The original assembly in src/original/asm (scripts/extract_asm.py): one file per function, each included by
    # its own C file, with the same signature as the C body.
    add_test(NAME extract_asm_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/extract_asm_tests.py")
    # The scores of the C bodies of those functions (scripts/score_c.py), on object files that the test writes. The part that
    # disassembles is skipped where Python has no capstone.
    add_test(NAME score_c_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/score_c_tests.py")
    # The synthetic test map's perimeter woods, cliff and mountains (scripts/testdata/make_boot_data.py):
    # a gap-free wall, gameplay objects and the checkpoint gate inside it. Pure geometry, no game data.
    add_test(NAME testdata_boundary_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/testdata_boundary_tests.py")
    # The synthetic test track itself (scripts/testdata/track): road shape, gates, opponent paths, hills, river,
    # scenery, and the race file that is written.
    add_test(NAME testdata_track_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_track.py")
    # The opponents' paths on both synthetic tracks (scripts/testdata/opponent_paths.py): sections long enough for
    # the engine to find their nodes, and speed limits that every vehicle can hold and brake for.
    add_test(NAME opponent_paths_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_opponent_paths.py")
    # The lakeside village track (scripts/testdata/lakeside) and its committed assets (assets/tracks/lakeside):
    # houses and trees clear of the roads, gates and opponent paths, engine limits, the files that are written.
    add_test(NAME lakeside_track_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_lakeside.py")
    # The race screen, the menus, the loading screen, fonts, names and tables (scripts/testdata/hud.py, menus.py, menuart.py,
    # assets/menu): what they say fits where it stands, and the pictures go with the numbers in the game.
    add_test(NAME testdata_screens_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_testdata.py")
    # Explosions, flames, smoke, splashes, blood and ripples (scripts/testdata/effects.py, assets/effects): sizes, soft
    # edges, the engine's limits, and that every picture a text file names is written.
    add_test(NAME testdata_effects_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_effects.py")
    # The pedestrians (scripts/testdata/peds.py, assets/peds): bones, sizes, moves, where they stand and appear.
    add_test(NAME testdata_peds_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_peds.py")
    # The vehicles in assets/vehicles/ (scripts/testdata/blender/cars): crush vertex limit, collision box, what comes
    # off, hinges, lamps, wheels against the car file, picture sizes. Reads the committed files without Blender.
    add_test(NAME vehicle_skin_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_skinned.py")
    # What the engine reads of a vehicle besides its shape: wheel actors, suspension grooves, scale, cockpit and grid
    # pictures, far model, lamp animation.
    add_test(NAME vehicle_file_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_vehicle_files.py")
    # The synthetic vehicles' tuned handling (scripts/testdata/vehicles/handling.py, written by
    # tools/autotune_handling.py): every stem tuned, power at the red-line top speed, grip split, turning
    # circles, car-file plumbing and the tuner's telemetry metrics. The tuning itself needs the game.
    add_test(NAME vehicle_handling_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_handling.py")
    # The synthetic Action Replay pictures (scripts/testdata/replay_controls.py): every picture that replay.c loads, on
    # the places and click areas in replay.c and grafdata.c.
    add_test(NAME testdata_replay_controls_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_replay_controls.py")
    # Damage/camera/suspension playtest helpers (scripts/testdata/tools/playtest_damage.py):
    # telemetry summaries and the crash-grid rewrite. The live crash/ram/bumps runs need the game.
    add_test(NAME vehicle_playtest_damage_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_playtest_damage.py")
    # What the comparison of two builds of the game says (scripts/testdata/tools/compare_runs.py), with a script in place
    # of the game. CI runs the comparison itself.
    add_test(NAME compare_runs_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_SOURCE_DIR}/scripts/testdata/test_compare_runs.py")
    # Android APK gameplay asset contract (LOADSCRN, manifest DATA/-only paths, host extract
    # simulation). No device/emulator/retail data; packaging/android/host-assets-smoke.sh covers
    # the slower full prepare-android-assets path.
    add_test(NAME android_apk_assets_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/android_apk_assets_tests.py")
    # The AppImage's icon against the size limit of appimagetool, which pull requests do not run.
    add_test(NAME appimage_icon_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/appimage_icon_tests.py")
    # Pointer globals re-declared as int in another file (64-bit truncation, e.g. gEffects_outlet).
    add_test(NAME extern_decl_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/extern_decl_tests.py")
    # src/overrides.h, the table of original functions that we wrap or replace, against both sides of it.
    add_test(NAME overrides_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/overrides_tests.py")
    # How the renderers' shaders are put together, with the mods' parts and without, and the C side of their data.
    add_test(NAME shaders_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/shaders_tests.py" "${CMAKE_COMMAND}")
    # What is in src/original but not from the original game, against tests/original_only_list.txt.
    add_test(NAME original_only_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/original_only_tests.py")
    # Plain C99 `inline` in sources the matching build (Visual C++ 5) compiles too.
    add_test(NAME matching_inline_tests
             COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/matching_inline_tests.py")
endif()
# Shared assertion helpers and runner for every c2_*_tests executable (tests/test_harness.h).
add_library(c2_test_harness STATIC test_harness.c)
target_include_directories(c2_test_harness INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
# c2_all_tests builds every suite: `cmake --build <dir> --target c2_all_tests && ctest --test-dir <dir>`.
add_custom_target(c2_all_tests)

# c2_add_test_suite(<name> [ASM <asm_*.c>...] [OPTIONAL_ASM <asm_*.c> <define>]... [MAP])
#
# Adds the c2_<name>_tests executable from tests/<name>_tests.c and registers it with CTest as <name>_tests.
# <name> can have a directory in front (mods/devtools): the executable and the test are named after the last part.
#   ASM           generated C-vs-asm bench sources that are committed (only active on _M_IX86 builds).
#   OPTIONAL_ASM  pairs of a generated bench source and the define the suite tests for: these are generated
#                 from the original executable by tests/regen_asm_*.sh and exist only on machines that have it,
#                 so each is linked (and its define set) only when the file is present.
#   MAP           also write an MSVC link map (used to locate the relocated asm jump tables).
function(c2_add_test_suite PATH)
    cmake_parse_arguments(PARSE_ARGV 1 SUITE "MAP" "" "ASM;OPTIONAL_ASM")
    get_filename_component(NAME "${PATH}" NAME)
    set(target c2_${NAME}_tests)
    add_executable(${target} ${PATH}_tests.c ${SUITE_ASM})
    while(SUITE_OPTIONAL_ASM)
        list(POP_FRONT SUITE_OPTIONAL_ASM asm_source asm_define)
        if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${asm_source}")
            target_sources(${target} PRIVATE ${asm_source})
            target_compile_definitions(${target} PRIVATE ${asm_define})
        endif()
    endwhile()
    target_link_libraries(${target} PRIVATE c2_test_harness c2_common BRender::BRender)
    # Port headers, as "sdl3/<name>.h" and "render/<driver>/<name>.h". Only the port and its tests see them.
    target_include_directories(${target} PRIVATE "${CMAKE_SOURCE_DIR}/src/port")
    if(MSVC AND SUITE_MAP)
        target_link_options(${target} PRIVATE "-MAP:$<TARGET_FILE_DIR:${target}>/${target}.map")
    endif()
    if(CARPOCALYPSE2_PLATFORM_SDL3 AND UNIX AND NOT APPLE)
        # The test executables pull in c2_platform's sdl3_casefix.c through
        # c2_common, so its __wrap_* symbols need the matching --wrap flags to
        # resolve __real_fopen/__real_open or the link fails on Linux.
        target_link_options(${target} PRIVATE "-Wl,--wrap=fopen" "-Wl,--wrap=open" "-Wl,--wrap=open64")
    endif()
    add_test(NAME ${NAME}_tests COMMAND ${target})
    add_dependencies(c2_all_tests ${target})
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
# The stand-in for the renderer (stand_in_renderer.h) goes into BRender's own state.
target_link_libraries(c2_hud_tests PRIVATE BRender::DDI)
c2_add_test_suite(frontend)
c2_add_test_suite(s3 OPTIONAL_ASM asm_wave4_f_s3.c C2_HAVE_ASM_WAVE4_F_S3)
c2_add_test_suite(math_util ASM asm_trig.c asm_brender_math.c
    OPTIONAL_ASM asm_utility_leaves.c C2_HAVE_ASM_UTILITY_LEAVES asm_wave4_f_math.c C2_HAVE_ASM_WAVE4_F_MATH)
c2_add_test_suite(brender_v1db ASM asm_brender_v1db.c)
target_link_libraries(c2_brender_v1db_tests PRIVATE BRender::DDI)
c2_add_test_suite(layout)
c2_add_test_suite(loading ASM asm_loading_leaves.c)

# Suites of the port's own code, in tests/port.
c2_add_test_suite(port/files)
target_link_libraries(c2_files_tests PRIVATE BRender::DDI)
c2_add_test_suite(port/fonts)
c2_add_test_suite(port/movie)
target_link_libraries(c2_movie_tests PRIVATE c2_movie)
c2_add_test_suite(port/network)
# Pixel conversion and shadow clipping are plain C, independent of citro3d.
c2_add_test_suite(port/pica_pixels)
target_sources(c2_pica_pixels_tests PRIVATE
    ../src/port/render/c3drend/pica_pixels.c ../src/port/render/c3drend/pica_geometry.c)
c2_add_test_suite(port/scene)
target_link_libraries(c2_scene_tests PRIVATE BRender::DDI)
c2_add_test_suite(port/speed)
c2_add_test_suite(port/winapi)
target_link_libraries(c2_winapi_tests PRIVATE BRender::DDI)

if(CARPOCALYPSE2_PLATFORM_SDL3)
    find_package(SDL3 REQUIRED CONFIG)
    if(UNIX)
        # What the game sends to the other computers, read from a socket.
        target_link_libraries(c2_net_tests PRIVATE c2_platform SDL3::SDL3)
        target_compile_definitions(c2_net_tests PRIVATE C2_TEST_SOCKETS)
    endif()
    c2_add_test_suite(port/display)
    target_link_libraries(c2_display_tests PRIVATE c2_platform SDL3::SDL3)
    c2_add_test_suite(port/directx)
    target_link_libraries(c2_directx_tests PRIVATE c2_platform SDL3::SDL3)
    c2_add_test_suite(port/joysticks)
    target_link_libraries(c2_joysticks_tests PRIVATE c2_platform SDL3::SDL3)
    c2_add_test_suite(port/films)
    target_link_libraries(c2_films_tests PRIVATE c2_films SDL3::SDL3)
    if(CARPOCALYPSE2_LAUNCHER)
        c2_add_test_suite(port/launcher)
        target_link_libraries(c2_launcher_tests PRIVATE c2_launcher_scene)
    endif()
    c2_add_test_suite(port/software)
    target_link_libraries(c2_software_tests PRIVATE c2_platform SDL3::SDL3)

    # Run the actual 3DS input and lower screen code without libctru. Give touch.h a second
    # set of names so that the host's own implementation can still be linked.
    c2_add_test_suite(n3ds/panel)
    target_sources(c2_panel_tests PRIVATE ../src/n3ds/controls.c ../src/n3ds/race_panel.c ../src/n3ds/second_screen.c)
    target_include_directories(c2_panel_tests PRIVATE "${CMAKE_SOURCE_DIR}/src")
    target_link_libraries(c2_panel_tests PRIVATE c2_platform SDL3::SDL3)
    target_compile_definitions(c2_panel_tests PRIVATE
        SDL3TouchInit=Panel_Init SDL3TouchControlsEnabled=Panel_Enabled SDL3TouchHandleEvent=Panel_HandleEvent
        SDL3TouchApplyKeys=Panel_ApplyKeys SDL3TouchDrawOverlay=Panel_DrawOverlay)
    # The console reads SETTINGS.TXT once per launch.
    set_tests_properties(panel_tests PROPERTIES ENVIRONMENT "C2_SECOND_SCREEN=1")
    add_test(NAME mirrored_screen_tests COMMAND c2_panel_tests driving)
    set_tests_properties(mirrored_screen_tests PROPERTIES ENVIRONMENT "C2_SECOND_SCREEN=0")

    # Suites of the Android app's code, in tests/android. They run on computers.
    c2_add_test_suite(android/touch)
    target_include_directories(c2_touch_tests PRIVATE "${CMAKE_SOURCE_DIR}/src")
    target_link_libraries(c2_touch_tests PRIVATE c2_platform SDL3::SDL3)
    if(UNIX)
        # This one includes Android's own files, which use POSIX.
        c2_add_test_suite(android/startup)
        target_include_directories(c2_startup_tests PRIVATE "${CMAKE_SOURCE_DIR}/src")
        target_link_libraries(c2_startup_tests PRIVATE SDL3::SDL3)
    endif()
endif()

# The mods' own suites, in tests/mods. The classic build has neither the mods nor these, unless it has the developer tools.
if(CARPOCALYPSE2_DEVTOOLS)
    c2_add_test_suite(mods/devtools)
    target_include_directories(c2_devtools_tests PRIVATE "${CMAKE_SOURCE_DIR}/src/mods")
endif()
if(CARPOCALYPSE2_MODS)
    foreach(mod ambient_occlusion draw_distance eye_adaptation grading lights smooth_fonts sun_shadows texture_filtering widescreen)
        c2_add_test_suite(mods/${mod})
        target_include_directories(c2_${mod}_tests PRIVATE "${CMAKE_SOURCE_DIR}/src/mods")
    endforeach()
    # The stand-in for the renderer (stand_in_renderer.h) goes into BRender's own state.
    target_link_libraries(c2_smooth_fonts_tests PRIVATE BRender::DDI)
    target_link_libraries(c2_sun_shadows_tests PRIVATE BRender::DDI)
    target_link_libraries(c2_widescreen_tests PRIVATE BRender::DDI)
    # The mods' part of the SDL3 GPU renderer, which sees that library's private headers.
    if(TARGET sdl3gpurend)
        c2_add_test_suite(mods/gpu_effects)
        target_compile_definitions(c2_gpu_effects_tests PRIVATE $<TARGET_PROPERTY:sdl3gpurend,COMPILE_DEFINITIONS>)
        target_include_directories(c2_gpu_effects_tests PRIVATE $<TARGET_PROPERTY:sdl3gpurend,INCLUDE_DIRECTORIES>)
        target_link_libraries(c2_gpu_effects_tests PRIVATE sdl3gpurend BRender::DDI SDL3::SDL3)
        set_target_properties(c2_gpu_effects_tests PROPERTIES C_STANDARD 11)
    endif()
endif()
