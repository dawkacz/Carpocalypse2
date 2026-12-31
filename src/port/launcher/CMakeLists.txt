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
add_subdirectory("${fltk_SOURCE_DIR}" "${fltk_BINARY_DIR}" EXCLUDE_FROM_ALL)

add_executable(carpocalypse2_launcher WIN32 launcher.cxx launcher_choices.h)
set_target_properties(carpocalypse2_launcher PROPERTIES OUTPUT_NAME "carpocalypse2-launcher")
target_compile_features(carpocalypse2_launcher PRIVATE cxx_std_11)
target_include_directories(carpocalypse2_launcher PRIVATE "${PROJECT_SOURCE_DIR}/src/port")
target_link_libraries(carpocalypse2_launcher PRIVATE fltk::fltk)
