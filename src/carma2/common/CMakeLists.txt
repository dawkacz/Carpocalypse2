add_library(carpocalypse2_headers INTERFACE)
target_include_directories(carpocalypse2_headers INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>"
)

add_library(c2_common STATIC
    ../include/carpocalypse2_macros.h
    ../include/carpocalypse2_types.h

    aiworld.c
    aiworld.h
    animation.c
    animation.h
    apo.c
    apo.h
    brucetrk.c
    brucetrk.h
    camera.c
    camera.h
    car.c
    car.h
    compress.c
    compress.h
    controls.c
    controls.h
    crush.c
    crush.h
    crush1.c
    crush1.h
    crush2.c
    crush2.h
    cutscene.c
    cutscene.h
    demo.c
    demo.h
    depth.c
    depth.h
    displays.c
    displays.h
    drfile.c
    drfile.h
    drmem.c
    drmem.h
    drone.c
    drone.h
    errors.c
    errors.h
    explosions.c
    explosions.h
    finteray.c
    finteray.h
    flap.c
    flap.h
    flicplay.c
    flicplay.h
    fog.c
    fog.h
    font.c
    font.h
    frontend.c
    frontend.h
    frontend_changecar.c
    frontend_changecar.h
    frontend_controls.c
    frontend_controls.h
    frontend_credits.c
    frontend_credits.h
    frontend_graphics.c
    frontend_graphics.h
    frontend_loadgame.c
    frontend_loadgame.h
    frontend_main.c
    frontend_main.h
    frontend_netsync.c
    frontend_netsync.h
    frontend_network.c
    frontend_network.h
    frontend_network_options.c
    frontend_network_options.h
    frontend_networksummary.c
    frontend_networksummary.h
    frontend_newgame.c
    frontend_newgame.h
    frontend_options.c
    frontend_options.h
    frontend_quit.c
    frontend_quit.h
    frontend_startgame.c
    frontend_startgame.h
    frontend_wrecks.c
    frontend_wrecks.h
    funk.c
    funk.h
    funks.c
    funks.h
    globvars.c
    globvars.h
    globvrbm.c
    globvrbm.h
    globvrkm.c
    globvrkm.h
    globvrme.c
    globvrme.h
    globvrpb.c
    globvrpb.h
    grafdata.c
    grafdata.h
    graphics.c
    graphics.h
    graphics1.c
    graphics1.h
    graphics2.c
    graphics2.h
    graphics3.c
    graphics3.h
    hull.c
    hull.h
    init.c
    init.h
    input.c
    input.h
    interface.c
    interface.h
    interface-changecar.c
    interface-changecar.h
    interface-graphics.c
    interface-graphics.h
    interface-main.c
    interface-main.h
    interface-netsync.c
    interface-netsync.h
    interface-network.c
    interface-network.h
    interface-network_options.c
    interface-network_options.h
    interface-networksummary.c
    interface-networksummary.h
    interface-newgame.c
    interface-newgame.h
    interface-options.c
    interface-options.h
    interface-quit.c
    interface-quit.h
    interface-scrollers.c
    interface-startgame.c
    interface-startgame.h
    interface-wrecks.c
    interface-wrecks.h
    intrface.c
    intrface.h
    istring.c
    istring.h
    joystick.c
    joystick.h
    lighting.c
    lighting.h
    loading.c
    loading.h
    loading1.c
    loading1.h
    loading2.c
    loading2.h
    loading3.c
    loading3.h
    loadsave.c
    loadsave.h
    loadtif.c
    loadtif.h
    loadtif_zlib.c
    loadtif_zlib.h
    main.c
    main.h
    mainloop.c
    mainloop.h
    mainmenu.c
    mainmenu.h
    matching_globals.c
    menuoptions.c
    menuoptions.h
    movie.c
    movie.h
    netgame.c
    netgame.h
    network.c
    network.h
    newgame.c
    newgame.h
    oil.c
    oil.h
    opponent.c
    opponent.h
    oppoproc.c
    oppoproc.h
    options.c
    options.h
    packfile.c
    packfile.h
    pedestrn.c
    pedestrn.h
    phil.c
    phil.h
    physics.c
    physics.h
    physics_collision.c
    collision_debug.c
    collision_debug.h
    testdrive.c
    testdrive.h
    piping.c
    piping.h
    polyfont.c
    polyfont.h
    powerup.c
    powerup.h
    powerups.c
    powerups.h
    pratcam.c
    pratcam.h
    racemem.c
    racemem.h
    racestrt.c
    racestrt.h
    racesumm.c
    racesumm.h
    radhelp.c
    radhelp.h
    raycast.c
    raycast.h
    replay.c
    replay.h
    replay_callbacks.c
    replay_callbacks.h
    replay_workers.c
    runtime.c
    runtime.h
    shrapnel.c
    shrapnel.h
    skidmark.c
    skidmark.h
    smash.c
    smash.h
    smashing.c
    smashing.h
    sound.c
    sound.h
    spark.c
    spark.h
    structur.c
    structur.h
    temp.c
    temp.h
    timer.c
    timer.h
    timers.c
    timers.h
    tinted.c
    tinted.h
    tintedpoly.c
    tintedpoly.h
    trig.c
    trig.h
    utility.c
    utility.h
    video.c
    video.h
    volume.c
    volume.h
    win95net.c
    win95net.h
    win95sys.c
    win95sys.h
    world.c
    world.h
    world1.c
    world1.h
    world2.c
    world2.h
    world3.c
    world3.h
)
target_include_directories(c2_common
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
)
target_link_libraries(c2_common
    PUBLIC
        carpocalypse2_headers
        BRender::Headers
        c2_hooks
        c2_platform
        S3::S3
        TIFF::TIFF
        ZLIB::ZLIB
        QuickTime::Dummy
        Smackw32::Smackw32
)
if(CARPOCALYPSE2_PLATFORM_WIN32)
    target_link_libraries(c2_common PUBLIC DirectX::dinput)
endif()

if(CARPOCALYPSE2_MATCHING)
    # The exact build includes the original assembly from src/original/asm/game/<source>/ in <source>.c.
    # Visual C++ 5 cannot report the files it includes, so name them here: otherwise editing one does not
    # recompile <source>.c.
    target_include_directories(c2_common PRIVATE "${PROJECT_SOURCE_DIR}/src/original")
    file(GLOB asm_files CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/src/original/asm/game/*/*.c")
    foreach(asm_file IN LISTS asm_files)
        get_filename_component(asm_dir "${asm_file}" DIRECTORY)
        get_filename_component(asm_source "${asm_dir}" NAME)
        set_property(SOURCE "${asm_source}.c" APPEND PROPERTY OBJECT_DEPENDS "${asm_file}")
    endforeach()
endif()

# Action Replay movie export (sdlmovie.c, non-matching builds only) writes QuickTime movies through SDL3's
# SDL_IOStream. The SDL3 platform always has SDL3; a non-matching Win32-platform build uses it when it can be
# found and otherwise compiles sdlmovie.c without C2_HAVE_SDL3_MOVIE, which reports movie export as unavailable.
if(NOT CARPOCALYPSE2_MATCHING)
    if(CARPOCALYPSE2_PLATFORM_SDL3)
        find_package(SDL3 REQUIRED CONFIG)
    else()
        find_package(SDL3 CONFIG QUIET)
    endif()
    target_sources(c2_common PRIVATE sdlmovie.c sdlmovie.h)
    if(TARGET SDL3::SDL3)
        target_link_libraries(c2_common PUBLIC SDL3::SDL3)
        target_compile_definitions(c2_common PUBLIC C2_HAVE_SDL3_MOVIE)
    endif()
endif()

c2_forbid_mixed_declarations(c2_common)

if(NOT MSVC)
    # The sources keep Visual C++'s #pragma auto_inline / inline_depth /
    # optimize because the matching build needs them for codegen; gcc and
    # clang ignore them with one warning each (~340), which buries the
    # diagnostics that matter.
    target_compile_options(c2_common PRIVATE -Wno-unknown-pragmas)
endif()
