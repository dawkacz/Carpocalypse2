# Finds what the game asks for by name: files in another mix of upper and lower case (any_case.c), pictures that a material
# file names with their extension (map_names.c), and packs in a folder of their own (pack_in_folder.c). Reads encoded text
# files (encoded_text.c) and writes the game's log (diagnostics.c), two things that the retail game has lost. Gives the
# sky a material (sky_material.c). Says where the game's data is (source_location.c). Part of every build except the
# exact one.
add_library(c2_files STATIC
    any_case.c
    diagnostics.c
    encoded_text.c
    map_names.c
    pack_in_folder.c
    sky_material.c
    source_location.c
)
target_include_directories(c2_files PRIVATE "${CMAKE_SOURCE_DIR}/src/port")
target_link_libraries(c2_files PUBLIC c2_common)
if(CARPOCALYPSE2_PLATFORM_SDL3 AND UNIX AND NOT APPLE)
    # The linker puts the port's fopen() in place of the C library's (see src/CMakeLists.txt).
    target_compile_definitions(c2_files PRIVATE CARPOCALYPSE2_CASEFIX_WRAP)
endif()

# The game and BRender call the functions that these files define, and those call the game and BRender.
target_link_libraries(c2_common PRIVATE c2_files)
target_link_libraries(brender-static PRIVATE c2_files)
