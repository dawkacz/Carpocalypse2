# What the original does with far more work than it needs, which small devices feel. The results are the same. Part of every
# build except the exact one.
add_library(c2_speed STATIC
    track_edges.c
)
target_link_libraries(c2_speed PUBLIC c2_common)

# The game calls the functions that these files define, and those call the game.
target_link_libraries(c2_common PRIVATE c2_speed)
