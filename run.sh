#!/bin/bash
cd "$(dirname "$0")" || exit 1
sdl_flags=$(pkg-config --cflags --libs sdl3 sdl3-image) || exit 1
cc -std=c17 -Wall -Wextra maquette_testPP.c $sdl_flags -o productivity-pet || exit 1
if [ "${1:-}" != --build-only ]; then
    exec ./productivity-pet
fi