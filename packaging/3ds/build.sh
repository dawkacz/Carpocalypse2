#!/usr/bin/env bash
# Build the pinned SDL3 and the game with the same devkitARM toolchain.
# The optional argument is an out-of-tree build directory. SDL3_SOURCE may point
# to an existing checkout, in which case this script needs no network access.
set -eu
root=$(cd "$(dirname "$0")/../.." && pwd)
build=${1:-"$root/build-3ds"}
mkdir -p "$build"
build=$(cd "$build" && pwd)
toolchain="${DEVKITPRO:?Set DEVKITPRO to the devkitPro installation}/cmake/3DS.cmake"
if [[ ! -f "$toolchain" ]]; then
    echo "Missing 3DS toolchain: $toolchain" >&2
    exit 1
fi

if [[ -z "${SDL3_SOURCE:-}" ]]; then
    version=$(tr -d '\r\n' < "$root/.github/sdl3-version.txt")
    SDL3_SOURCE="$build/SDL-$version"
    if [[ ! -f "$SDL3_SOURCE/CMakeLists.txt" ]]; then
        git clone --depth 1 --branch "$version" https://github.com/libsdl-org/SDL.git "$SDL3_SOURCE"
    fi
fi

common=(-DCMAKE_TOOLCHAIN_FILE="$toolchain" -DCMAKE_BUILD_TYPE=Release)
cmake -S "$SDL3_SOURCE" -B "$build/sdl" "${common[@]}" \
    -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST_LIBRARY=OFF \
    -DCMAKE_INSTALL_PREFIX="$build/prefix" -DCMAKE_INSTALL_LIBDIR=lib
cmake --build "$build/sdl" --target install --parallel "${CMAKE_BUILD_PARALLEL_LEVEL:-4}"

cmake -S "$root" -B "$build" "${common[@]}" \
    -DSDL3_DIR="$build/prefix/lib/cmake/SDL3"
cmake --build "$build" --target carpocalypse2_3dsx --parallel "${CMAKE_BUILD_PARALLEL_LEVEL:-4}"
test -s "$build/carpocalypse2.3dsx"
echo "Built $build/carpocalypse2.3dsx"
