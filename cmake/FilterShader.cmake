# Filters ##ifdef blocks out of a shared GLSL source for the SDL3GPU backend.
#
# Usage:
#   cmake -DINPUT=in.glsl -DOUTPUT=out.glsl -DKEEP=SDL3GPU [-DMODS=<folder>] -P FilterShader.cmake
#
# The shared shaders in src/port/render/commonrend/ mark per-backend sections with
# ##ifdef SDL3GPU / ##ifdef GL_ES / ##ifdef GL_CORE / ##else / ##endif markers
# (double-hash so that neither the GLSL compiler nor glslang ever sees them).
# The GL driver strips these in C (glrend/video.c preprocessShader); this
# script does the same for the SDL3GPU driver so glslang only receives a plain
# shader with a literal-first #version line.
#
# KEEP is the block to retain ("SDL3GPU"). Blocks for other backends are
# dropped. Lines with no ##ifdef block always pass through, so shaders without
# markers are filtered unchanged. Blocks do not nest.
#
# ##ifdef MODS is where the mods add to a shader. It is kept when MODS names
# the folder that their parts are in (src/mods), and dropped without it, as in
# the classic build and the GL driver. ##include "<file>" puts in a file of
# that folder, which can include others.
#
# The line loop uses a string marker + while() rather than CMake lists, because
# list conversion mangles trailing backslashes (GLSL macro continuations) and
# semicolons.

if(NOT DEFINED INPUT OR NOT DEFINED OUTPUT OR NOT DEFINED KEEP)
    message(FATAL_ERROR "Usage: cmake -DINPUT=in.glsl -DOUTPUT=out.glsl -DKEEP=SDL3GPU [-DMODS=<folder>] -P FilterShader.cmake")
endif()

# Appends the filtered lines of a file to `out`.
function(filter_shader path)
    file(READ "${path}" raw)
    string(REPLACE "\r\n" "\n" raw "${raw}")
    string(REPLACE "\r" "\n" raw "${raw}")
    string(REPLACE "\n" "__VKNL__" work "${raw}")
    # whether the lines of the current block, or outside of any, stay
    set(emit TRUE)

    while(NOT work STREQUAL "")
        string(FIND "${work}" "__VKNL__" idx)
        if(idx EQUAL -1)
            set(line "${work}")
            set(work "")
        else()
            string(SUBSTRING "${work}" 0 ${idx} line)
            math(EXPR next "${idx} + 8")
            string(SUBSTRING "${work}" ${next} -1 work)
        endif()

        if(line STREQUAL "##ifdef MODS")
            set(emit FALSE)
            if(NOT "${MODS}" STREQUAL "")
                set(emit TRUE)
            endif()
        elseif(line MATCHES "^##ifdef (.*)$")
            set(emit FALSE)
            if(CMAKE_MATCH_1 STREQUAL KEEP)
                set(emit TRUE)
            endif()
        elseif(line STREQUAL "##else")
            if(emit)
                set(emit FALSE)
            else()
                set(emit TRUE)
            endif()
        elseif(line STREQUAL "##endif")
            set(emit TRUE)
        elseif(NOT emit)
        elseif(line MATCHES "^##include \"(.*)\"$")
            filter_shader("${MODS}/${CMAKE_MATCH_1}")
        else()
            string(APPEND out "${line}\n")
        endif()
    endwhile()
    set(out "${out}" PARENT_SCOPE)
endfunction()

set(out "")
filter_shader("${INPUT}")
file(WRITE "${OUTPUT}" "${out}")
