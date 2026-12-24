#!/bin/bash
cd "$(dirname "$0")"
gcc -Wall -Wextra clothe.c list.c OUT.c pommodoro.c productivity_pet_main.c shop.c variables.c -o pet.exe $(pkg-config --cflags --libs sdl3 sdl3-image sdl3-ttf) && ./pet.exe