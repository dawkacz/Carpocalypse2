project(c3drend C)

# The driver for the graphics chip of the Nintendo 3DS. Shares render/commonrend with glrend and sdl3gpurend, but for
# modelrender.c, and ext_procs.c, which is for the callbacks of those.

set(REND_COMMON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../commonrend")
include(${CMAKE_CURRENT_SOURCE_DIR}/../cmake/commonrend.cmake)
brender_common_sources(${REND_COMMON_DIR})
list(REMOVE_ITEM BR_COMMON_STATE_FILES ${REND_COMMON_DIR}/modelrender.c)
list(REMOVE_ITEM BR_COMMON_OBJ_FILES ${REND_COMMON_DIR}/ext_procs.c)

# The shaders, as program code in a C array, and as a header with the numbers of their inputs.
find_program(BIN2S_EXE NAMES bin2s HINTS "$ENV{DEVKITPRO}/tools/bin" REQUIRED)
set(SHADER_FILES)
foreach(shader model flat)
    set(source "${CMAKE_CURRENT_SOURCE_DIR}/${shader}.v.pica")
    set(binary "${CMAKE_CURRENT_BINARY_DIR}/${shader}.shbin")
    set(numbers "${CMAKE_CURRENT_BINARY_DIR}/${shader}_vsh.h")
    set(assembly "${CMAKE_CURRENT_BINARY_DIR}/${shader}_shbin.s")
    set(header "${CMAKE_CURRENT_BINARY_DIR}/${shader}_shbin.h")
    add_custom_command(
        OUTPUT ${binary} ${numbers}
        COMMAND ${CTR_PICASSO_EXE} -o ${binary} -h ${numbers} ${source}
        DEPENDS ${source}
        COMMENT "Assembling ${shader}.v.pica"
        VERBATIM
    )
    add_custom_command(
        OUTPUT ${assembly} ${header}
        COMMAND ${BIN2S_EXE} -a 4 -H ${header} ${binary} > ${assembly}
        DEPENDS ${binary}
        COMMENT "Embedding ${shader}.shbin"
        VERBATIM
    )
    list(APPEND SHADER_FILES ${numbers} ${assembly} ${header})
endforeach()
enable_language(ASM)

add_library(c3drend-headers INTERFACE)
target_include_directories(c3drend-headers INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>)

add_library(c3drend STATIC
    ${BR_COMMON_STATE_FILES}
    ${BR_COMMON_RENDERER_FILES}
    ${BR_COMMON_OBJ_FILES}
    ${SHADER_FILES}
    ../glrend/compat/compat.c
    brc3drend.h
    devpixmp.c
    devpixmp.h
    devpmc3d.c
    drv_ip.h
    gstored.h
    gv1buckt.c
    gv1buckt.h
    modelrender.c
    pica_geometry.c
    pica_geometry.h
    pica_pixels.c
    pica_pixels.h
    sbuffer.c
    sbuffer.h
    scene.c
    video.c
    video.h
)

brender_common_target_setup(c3drend BREND_DRIVER_C3D C3D c3d "c3drend")

target_link_libraries(c3drend PUBLIC c3drend-headers PRIVATE citro3d c2_hooks)
target_compile_definitions(c3drend PRIVATE BASED_FLOAT=1 BASED_FIXED=0)
target_include_directories(c3drend PRIVATE
    "${CMAKE_CURRENT_BINARY_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/../glrend/compat"
    "${BRENDER_DIR}/drivers/ddi"
    "${BRENDER_DIR}"
    "${BRENDER_DIR}/include/brender"
)
set_target_properties(c3drend PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED TRUE
    EXPORT_NAME "Drivers::C3DREND"
    FOLDER "BRender/Drivers"
)

add_library(BRender::Drivers::C3DREND::Headers ALIAS c3drend-headers)
add_library(BRender::Drivers::C3DREND ALIAS c3drend)
