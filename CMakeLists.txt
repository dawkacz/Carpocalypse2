cmake_minimum_required(VERSION 3.25...4.2)

cmake_policy(SET CMP0091 NEW)

project(carpocalypse2 C)

include(CMakeDependentOption)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}" CACHE PATH "Runtime directory")

message(STATUS "Compiler: ${CMAKE_C_COMPILER_ID} ${CMAKE_C_COMPILER_VERSION}")
# Carmageddon 2 was built with Visual Studio 5 (MSVC 11.0)
if(WIN32 AND CMAKE_C_COMPILER_ID STREQUAL "MSVC" AND CMAKE_C_COMPILER_VERSION VERSION_EQUAL "11.0")
    option(CARPOCALYPSE2_MATCHING "Matching build" TRUE)
else()
    set(CARPOCALYPSE2_MATCHING FALSE CACHE BOOL "Matching build")
endif()

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
if(CARPOCALYPSE2_MATCHING)
    message(STATUS "Matching build")
    add_compile_definitions(-DCARPOCALYPSE2_MATCHING)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "")
    # Embed debug information (/Z7) for Debug and RelWithDebInfo configuration type
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:Embedded>")
#    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>")

    set(CMAKE_C_FLAGS "/W3 /GX /DWIN32 /D_WINDOWS")
    set(CMAKE_C_FLAGS_DEBUG "/Gm /Od /D_DEBUG /MLd")
    set(CMAKE_C_FLAGS_RELEASE "/O2 /Ob2 /G5 /DNDEBUG /ML /Oy")
    set(CMAKE_C_FLAGS_RELWITHDEBINFO "/O2 /Ob2 /G5 /DNDEBUG /ML /Oy")
    set(CMAKE_C_FLAGS_MINSIZEREL "/Os /DNDEBUG /ML")

    set(CMAKE_CXX_FLAGS "${CMAKE_C_FLAGS}")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE}")
    set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "${CMAKE_CXX_FLAGS_RELWITHDEBINFO}")
    set(CMAKE_CXX_FLAGS_MINSIZEREL "${CMAKE_CXX_FLAGS_MINSIZEREL}")

    set(CMAKE_EXE_LINKER_FLAGS "/machine:I386")
    set(CMAKE_EXE_LINKER_FLAGS_DEBUG "/incremental:yes /debug")
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE "/incremental:no")
    set(CMAKE_EXE_LINKER_FLAGS_RELWITHDEBINFO "/incremental:no /debug")# /OPT:REF")
    set(CMAKE_EXE_LINKER_FLAGS_MINSIZEREL "/incremental:no")

    set(CMAKE_STATIC_LINKER_FLAGS "/machine:I386")

    set(CMAKE_SHARED_LINKER_FLAGS "/machine:I386")
    set(CMAKE_SHARED_LINKER_FLAGS_DEBUG "/incremental:yes /debug")
    set(CMAKE_SHARED_LINKER_FLAGS_RELEASE "/incremental:no")
    set(CMAKE_SHARED_LINKER_FLAGS_RELWITHDEBINFO "/incremental:no /debug")
    set(CMAKE_SHARED_LINKER_FLAGS_MINSIZEREL "/incremental:no")
endif()

if(CARPOCALYPSE2_MATCHING)
    include_directories("${PROJECT_SOURCE_DIR}/src/original/msvc500/include")
    add_compile_definitions(-DCARPOCALYPSE2_MATCHING)
    # Functions whose C does not match yet: compile their original assembly
    # (src/original/asm, one file per function) in place of the C body.
    # Without it (the preset exact-c) the compiler gets the C that players run,
    # and scripts/score_c.py says how close that comes to the original.
    option(CARPOCALYPSE2_ORIGINAL_ASM "Compile the original assembly of functions whose C does not match yet" ON)
    if(CARPOCALYPSE2_ORIGINAL_ASM)
        add_compile_definitions(C2_USE_ASM)
    endif()
    add_compile_options(-Gr) # __fastcall calling convention
endif()

set(CARPOCALYPSE2_PLATFORM_CHOICES)
if(WIN32)
    list(APPEND CARPOCALYPSE2_PLATFORM_CHOICES "WIN32")
endif()
if(NOT CARPOCALYPSE2_MATCHING)
    list(APPEND CARPOCALYPSE2_PLATFORM_CHOICES "SDL3")
endif()
if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(CARPOCALYPSE2_PLATFORM_DEFAULT "WIN32")
else()
    set(CARPOCALYPSE2_PLATFORM_DEFAULT "SDL3")
endif()
set(CARPOCALYPSE2_PLATFORM "${CARPOCALYPSE2_PLATFORM_DEFAULT}" CACHE STRING "carpocalypse2 platform")
set_property(CACHE CARPOCALYPSE2_PLATFORM PROPERTY STRINGS "${CARPOCALYPSE2_PLATFORM_CHOICES}")
if(NOT CARPOCALYPSE2_PLATFORM IN_LIST CARPOCALYPSE2_PLATFORM_CHOICES)
    message(FATAL_ERROR "Invalid CARPOCALYPSE2_PLATFORM=${CARPOCALYPSE2_PLATFORM} (choices=${CARPOCALYPSE2_PLATFORM_CHOICES})")
endif()
message(STATUS "CARPOCALYPSE2_PLATFORM=${CARPOCALYPSE2_PLATFORM} (choices=${CARPOCALYPSE2_PLATFORM_CHOICES})")
foreach(choice IN LISTS CARPOCALYPSE2_PLATFORM_CHOICES)
    if(CARPOCALYPSE2_PLATFORM STREQUAL "${choice}")
        set(CARPOCALYPSE2_PLATFORM_${choice} TRUE)
    else()
        set(CARPOCALYPSE2_PLATFORM_${choice} FALSE)
    endif()
endforeach()
if(CARPOCALYPSE2_PLATFORM_WIN32)
    # The code has to tell the win32 platform apart from a Windows build of the
    # SDL3 platform: only the former has DirectInput and DirectSound
    # (original/include/c2_dinput.h and C2_BY_SDL3 in overrides.h).
    add_compile_definitions(CARPOCALYPSE2_PLATFORM_WIN32)
endif()

option(KEEP_ACTIVE_IN_BACKGROUND "Keep the game active when alt-tabbing to another application" OFF)
cmake_dependent_option(CARPOCALYPSE2_VENDORED "Use vendored dependencies" ON "NOT CARPOCALYPSE2_MATCHING" ON)
option(CARPOCALYPSE2_WERROR "Treat warnings as errors" OFF)
cmake_dependent_option(CARPOCALYPSE2_FIX_BUGS "Fix carpocalypse2 bugs" ON "NOT CARPOCALYPSE2_MATCHING" OFF)
# The 3DS has its own driver and no desktop GPU effects.
cmake_dependent_option(CARPOCALYPSE2_MODS "Build our changes to the game (src/mods); OFF is the classic build" ON "NOT CARPOCALYPSE2_MATCHING;NOT NINTENDO_3DS" OFF)
# The developer tools are part of the mods. The classic build has them only when asked, to compare it with the enhanced one
# (scripts/testdata/tools/compare_runs.py).
cmake_dependent_option(CARPOCALYPSE2_DEVTOOLS "Build the developer tools (src/mods/devtools) into the classic build" OFF
    "NOT CARPOCALYPSE2_MODS;NOT CARPOCALYPSE2_MATCHING" "${CARPOCALYPSE2_MODS}")
# Off by default: it needs a C++ compiler, and downloads FLTK.
cmake_dependent_option(CARPOCALYPSE2_LAUNCHER "Build the launcher (src/port/launcher)" OFF
    "CARPOCALYPSE2_PLATFORM_SDL3;NOT ANDROID" OFF)

if(NOT MSVC)
    add_compile_options(-Wno-format-overflow)
    # The original is x86 code where plain char is signed; the game relies on it (e.g. clever-text font
    # switches are bytes >= 0x80 tested with `c < 0` in DRPixelmapCleverText). ARM/AArch64 (Android, Linux)
    # default to unsigned char, which drew every HUD string in its first font. Pinned in sdl3.c.
    add_compile_options(-fsigned-char)
endif()

if(NINTENDO_3DS)
    # Its C library has int32_t as long, which is as large as an int but not the same type to the compiler. The original
    # mixes both, as everybody did, and every other system that we build for has int32_t as int.
    add_compile_options(-U__INT32_TYPE__ -D__INT32_TYPE__=int -U__UINT32_TYPE__ "-D__UINT32_TYPE__=unsigned int")
endif()

if(CARPOCALYPSE2_VENDORED)
    add_subdirectory(external/libtiff EXCLUDE_FROM_ALL)
    add_subdirectory(external/zlib EXCLUDE_FROM_ALL)
else()
    find_package(TIFF REQUIRED)
    find_package(ZLIB REQUIRED)
endif()

add_subdirectory(external/dummyqt)
if(CARPOCALYPSE2_PLATFORM_WIN32)
    # Only the original Win32 joystick driver links this x86 DLL.
    add_subdirectory(external/iforce2)
endif()
add_subdirectory(external/smackw32)
if(CARPOCALYPSE2_PLATFORM_SDL3 AND NOT CARPOCALYPSE2_MATCHING)
    add_subdirectory(external/libsmacker)
endif()

if(MSVC AND CARPOCALYPSE2_VENDORED)
    add_subdirectory(external/dxsdk EXCLUDE_FROM_ALL)
else()
    if(MSVC)
        set(dxsdk_path "${CMAKE_CURRENT_SOURCE_DIR}/external/dxsdk/dxsdk/lib")

        add_library(DirectX::dinput SHARED IMPORTED)
        find_library(DINPUT_LIBRARY NAMES dinput PATHS "${dxsdk_path}")
        set_property(TARGET DirectX::dinput PROPERTY IMPORTED_IMPLIB "${DINPUT_LIBRARY}")

        add_library(DirectX::dxguid SHARED IMPORTED)
        find_library(DXGUID_LIBRARY NAMES dxguid PATHS "${dxsdk_path}")
        set_property(TARGET DirectX::dxguid PROPERTY IMPORTED_IMPLIB "${DXGUID_LIBRARY}")

        add_library(DirectX::d3dim SHARED IMPORTED)
        find_library(D3DIM_LIBRARY NAMES d3dim PATHS "${dxsdk_path}")
        set_property(TARGET DirectX::d3dim PROPERTY IMPORTED_IMPLIB "${D3DIM_LIBRARY}")
    else()
        add_library(DirectX_dinput INTERFACE)
        target_link_libraries(DirectX_dinput INTERFACE "dinput")
        add_library(DirectX::dinput ALIAS DirectX_dinput)

        add_library(DirectX_dxguid INTERFACE)
        target_link_libraries(DirectX_dxguid INTERFACE "dxguid")
        add_library(DirectX::dxguid ALIAS DirectX_dxguid)

        add_library(DirectX_d3dim INTERFACE)
        target_link_libraries(DirectX_d3dim INTERFACE "d3dim")
        add_library(DirectX::d3dim ALIAS DirectX_d3dim)
    endif()
endif()

if(CARPOCALYPSE2_WERROR)
    if(MSVC)
        add_compile_options(/WX)
    else()
        add_compile_options(-Werror)
    endif()
endif()

# 64-bit / ABI gate. These diagnostics always mean a real portability bug in
# this tree: a pointer squeezed through a 32-bit integer (or an integer
# widened into a pointer), a call to an undeclared function (whose return
# value the compiler then truncates to int), or a pointer / callback passed
# with a type the callee will read with a different layout or return width.
# They are errors on the SDL3 port (every CI leg: Linux x86_64, Windows x64,
# Android arm64-v8a / armeabi-v7a), with or without CARPOCALYPSE2_WERROR, so a
# regression fails CI instead of becoming a crash on a 64-bit target.
#
# Not covered, on purpose:
#  - the matching build (Visual C++ 5, x86 only): it compiles the original
#    code, where none of these can truncate, and reccmp owns it;
#  - TODO(win32-gate): the original Win32 platform target (32-bit Windows
#    only, MinGW / MSVC x86) has no CI leg, so nothing proves its
#    win32/*.c sources are clean. Extend the condition below once it does.
#
# Do not add -w, -fpermissive, a (void*) function cast or a -Wno-error= /
# -Wno- for any of these to make a build pass; fix the site (see the
# port-verification skill's bug-pattern catalogue) instead.
if(NOT CARPOCALYPSE2_MATCHING AND NOT CARPOCALYPSE2_PLATFORM_WIN32)
    if(MSVC)
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            # C4311 / C4302 pointer truncation, C4312 int -> larger pointer;
            # C4013 call to an undeclared function (assumed to return int);
            # C4047 differing levels of indirection (int <-> pointer);
            # C4020 / C4029 / C4028 argument count or declaration mismatch;
            # C4022 / C4024 / C4133 incompatible pointer argument or
            # assignment; C4113 function-pointer parameter lists differ.
            add_compile_options(
                /we4311 /we4302 /we4312
                /we4013 /we4047
                /we4020 /we4028 /we4029
                /we4022 /we4024 /we4133 /we4113
            )
        endif()
    else()
        add_compile_options(
            "$<$<COMPILE_LANGUAGE:C>:-Werror=implicit-function-declaration>"
            "$<$<COMPILE_LANGUAGE:C>:-Werror=incompatible-pointer-types>"
            "$<$<COMPILE_LANGUAGE:C>:-Werror=int-conversion>"
            "$<$<COMPILE_LANGUAGE:C>:-Werror=pointer-to-int-cast>"
            "$<$<COMPILE_LANGUAGE:C>:-Werror=int-to-pointer-cast>"
            "$<$<COMPILE_LANGUAGE:C>:-Werror=return-type>"
        )
        if(CMAKE_C_COMPILER_ID MATCHES "Clang")
            # gcc reports function-pointer mismatches under
            # -Wincompatible-pointer-types; clang splits them out. clang's
            # -Wincompatible-pointer-types also covers dropped const.
            add_compile_options(
                "$<$<COMPILE_LANGUAGE:C>:-Werror=incompatible-function-pointer-types>"
            )
        else()
            # Same as clang's discards-qualifiers subgroup, so a gcc-only
            # change cannot break the clang (Android) legs.
            add_compile_options("$<$<COMPILE_LANGUAGE:C>:-Werror=discarded-qualifiers>")
        endif()
    endif()
endif()

# c2_forbid_mixed_declarations(<target>)
#
# Makes a declaration after a statement an error in <target>. For the targets
# the matching build compiles too: Visual C++ 5 is a C89 compiler and rejects
# it, but few people can run that build locally. This way every gcc and clang
# build reports it, not only the exact build check on the pull request
# (UpdateFireLights broke that build unnoticed). No-op with MSVC, which
# has no such warning, and in the matching build itself.
function(c2_forbid_mixed_declarations TARGET)
    if(NOT MSVC)
        target_compile_options(${TARGET} PRIVATE "$<$<COMPILE_LANGUAGE:C>:-Werror=declaration-after-statement>")
    endif()
endfunction()

if(KEEP_ACTIVE_IN_BACKGROUND)
    add_compile_definitions(KEEP_ACTIVE_IN_BACKGROUND)
endif()

if(NOT CARPOCALYPSE2_MATCHING)
    if(MSVC)
        add_compile_options(/GL- /W3)
        add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
    else()
        add_compile_options(-Wall -Wno-format-overflow)
    endif()
endif()

if(NOT CARPOCALYPSE2_MATCHING)
    enable_testing()
endif()

add_subdirectory(src)
if(NINTENDO_3DS)
    # Test the console's portable code on the host. The console only needs the game.
    add_subdirectory(packaging/3ds)
elseif(NOT CARPOCALYPSE2_MATCHING)
    add_subdirectory(tests)
endif()

set(CARM2_LOCATION "" CACHE FILEPATH "Path of Carmageddon II")
if(CARM2_LOCATION)
    add_custom_target(copy_carpocalypse2
        COMMEND "Copying carpocalypse2 to \"${CARM2_LOCATION}\""
        COMMAND "${CMAKE_COMMAND}" -E copy "$<TARGET_FILE_NAME:carpocalypse2>" "${CARM2_LOCATION}/$<TARGET_FILE_NAME:carpocalypse2>"
    )
endif()

if(CARPOCALYPSE2_MATCHING)
    include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/reccmp.cmake")

    reccmp_add_target(carpocalypse2 ID CARMA2_HW)
    reccmp_add_target(brender_driver_d3d ID D3D)

    reccmp_configure()
endif()
