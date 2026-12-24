#!/bin/bash
cd "$(dirname "$0")"
sdl_flags=$(pkg-config --cflags --libs sdl3 sdl3-image) || exit 1
gcc -Wall -Wextra clothe.c list.c OUT.c pommodoro.c productivity_pet_main.c shop.c variables.c -o pet.exe $sdl_flags && ./pet.exe