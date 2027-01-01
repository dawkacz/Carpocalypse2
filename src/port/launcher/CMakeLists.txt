# The launcher (launcher.cxx). Its window toolkit is FLTK, linked statically: one small program without files of its own.
enable_language(CXX)

# FLTK is not our code: without our warnings, some of which are errors.
set_directory_properties(PROPERTIES COMPILE_OPTIONS "" COMPILE_DEFINITIONS "")

set(FLTK_BUILD_EXAMPLES OFF)
set(FLTK_BUILD_FLTK_OPTIONS OFF)
set(FLTK_BUILD_FLUID OFF)
set(FLTK_BUILD_FORMS OFF)
set(FLTK_BUILD_GL OFF)
set(FLTK_BUILD_HTML_DOCS OFF)
set(FLTK_BUILD_PDF_DOCS OFF)
set(FLTK_BUILD_TEST OFF)
set(FLTK_MSVC_RUNTIME_DLL OFF)
# X11 only, which Wayland desktops run too: the Wayland backend brings in GTK, Pango and D-Bus.
set(FLTK_BACKEND_WAYLAND OFF)

include(FetchContent)
FetchContent_Declare(fltk
    URL "https://github.com/fltk/fltk/releases/download/release-1.4.5/fltk-1.4.5-source.tar.gz"
    URL_HASH SHA256=eede1fb2b8e9c2e581e77082e15252145855c79aad30070ee3b24aabe2f926f1
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    # There is no such folder, so this only downloads. add_subdirectory below can leave out what the launcher does not use.
    SOURCE_SUBDIR none
)
FetchContent_MakeAvailable(fltk)
# FLTK 1.4.5 defines copysign() itself, an error since Visual C++ 14.52, where the compiler has it built in.
# This is FLTK's own fix (its commit afdb76446): remove it with the next release.
file(READ "${fltk_SOURCE_DIR}/FL/math.h" fltk_math)
string(REPLACE "!defined(__MINGW32__)\n" "!defined(__MINGW32__) && (!defined(_MSC_VER) || _MSC_VER < 1800)\n" fltk_math_fixed "${fltk_math}")
if(NOT fltk_math_fixed STREQUAL fltk_math)
    file(WRITE "${fltk_SOURCE_DIR}/FL/math.h" "${fltk_math_fixed}")
endif()
add_subdirectory("${fltk_SOURCE_DIR}" "${fltk_BINARY_DIR}" EXCLUDE_FROM_ALL)

# The picture, in a library of its own for tests/port/launcher_tests.c. It is drawn 60 times a second, so it is optimised
# even where the build type leaves that out.
add_library(c2_launcher_scene STATIC emblem.h scene.c scene.h scene_models.c scene_panel.c scene_parts.h)
target_include_directories(c2_launcher_scene PUBLIC "${PROJECT_SOURCE_DIR}/src/port")
if(NOT MSVC)
    target_compile_options(c2_launcher_scene PRIVATE -O2)
    target_link_libraries(c2_launcher_scene PUBLIC m)
endif()

add_executable(carpocalypse2_launcher WIN32 launcher.cxx launcher_choices.h)
set_target_properties(carpocalypse2_launcher PROPERTIES OUTPUT_NAME "carpocalypse2-launcher")
target_compile_features(carpocalypse2_launcher PRIVATE cxx_std_11)
target_include_directories(carpocalypse2_launcher PRIVATE "${PROJECT_SOURCE_DIR}/src/port")
target_link_libraries(carpocalypse2_launcher PRIVATE c2_launcher_scene fltk::fltk)
