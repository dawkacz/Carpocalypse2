# What the game's network messages need on today's machines. Part of every build except the exact one.
add_library(c2_network STATIC
    aligned_messages.c
)
target_link_libraries(c2_network PUBLIC c2_common)

# The game calls the functions that aligned_messages.c defines, and those call the game.
target_link_libraries(c2_common PRIVATE c2_network)
