# What the game's fonts need on today's screens. Part of every build except the exact one.
add_library(c2_fonts STATIC
    glyph_quads.c
)
target_link_libraries(c2_fonts PUBLIC c2_common)

# The game calls the function that glyph_quads.c defines, and that one calls the game.
target_link_libraries(c2_common PRIVATE c2_fonts)
