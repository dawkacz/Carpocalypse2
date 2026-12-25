# Finds the game's files when their names are in another mix of upper and lower case. Part of every build except the exact
# one.
add_library(c2_files STATIC
    any_case.c
)
target_include_directories(c2_files PRIVATE "${CMAKE_SOURCE_DIR}/src/port")
target_link_libraries(c2_files PUBLIC c2_common)
if(CARPOCALYPSE2_PLATFORM_SDL3 AND UNIX AND NOT APPLE)
    # The linker puts the port's fopen() in place of the C library's (see src/CMakeLists.txt).
    target_compile_definitions(c2_files PRIVATE CARPOCALYPSE2_CASEFIX_WRAP)
endif()

# The game calls the functions that any_case.c defines, and those call the game.
target_link_libraries(c2_common PRIVATE c2_files)
