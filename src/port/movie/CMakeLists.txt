# Action Replay movies, in place of QuickTime: the recorder that the game calls (src/overrides.h) and the file writer.
# Part of every build except the exact one.
#
# The writer puts out QuickTime movies through SDL3's SDL_IOStream. The SDL3 platform always has SDL3; the Win32
# platform uses it when it can be found and otherwise compiles sdlmovie.c without C2_HAVE_SDL3_MOVIE, which reports
# movie export as unavailable.
if(CARPOCALYPSE2_PLATFORM_SDL3)
    find_package(SDL3 REQUIRED CONFIG)
else()
    find_package(SDL3 CONFIG QUIET)
endif()

add_library(c2_movie STATIC
    recorder.c
    recorder.h
    sdlmovie.c
    sdlmovie.h
)
target_include_directories(c2_movie INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(c2_movie PUBLIC c2_common)
if(TARGET SDL3::SDL3)
    target_link_libraries(c2_movie PUBLIC SDL3::SDL3)
    target_compile_definitions(c2_movie PUBLIC C2_HAVE_SDL3_MOVIE)
endif()

# The game calls the functions that the recorder defines, and the recorder calls the game.
target_link_libraries(c2_common PRIVATE c2_movie)
