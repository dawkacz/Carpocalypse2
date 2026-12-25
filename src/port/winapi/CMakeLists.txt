# The functions of Windows that the original code calls itself (src/original/include/c2_windows.h), for other systems
# (winapi.c), and how the game gives back memory (memory.c). Part of every build except the exact one.
add_library(c2_winapi STATIC
    memory.c
    winapi.c
)
target_link_libraries(c2_winapi PUBLIC c2_common)

# The game, BRender and the sound engine call the functions that these files define, and memory.c calls the game.
target_link_libraries(c2_common PRIVATE c2_winapi)
target_link_libraries(brender-static PRIVATE c2_winapi)
target_link_libraries(s3 PRIVATE c2_winapi)
