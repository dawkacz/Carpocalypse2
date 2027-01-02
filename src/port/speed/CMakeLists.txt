# What small and slow devices need: less work for the same results, and what goes wrong when a picture takes long. Part of
# every build except the exact one.
add_library(c2_speed STATIC
    race_start.c
    track_edges.c
)
target_link_libraries(c2_speed PUBLIC c2_common)

# The game calls the functions that these files define, and those call the game.
target_link_libraries(c2_common PRIVATE c2_speed)
