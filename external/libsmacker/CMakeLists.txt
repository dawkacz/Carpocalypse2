# Decodes Smacker films (LGPL-2.1 or later).
add_library(libsmacker STATIC
    smacker.c
    smacker.h
    smk_bitstream.c
    smk_bitstream.h
    smk_hufftree.c
    smk_hufftree.h
    smk_malloc.h
)
set_target_properties(libsmacker PROPERTIES PREFIX "")
target_include_directories(libsmacker PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
