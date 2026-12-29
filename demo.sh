#!/bin/bash
cd "$(dirname "$0")" || exit 1

# Copies de demo, recreees a chaque lancement
cp variables.h demo.h
sed 's/"variables.h"/"demo.h"/' variables.c > demo.c
sed 's/"variables.h"/"demo.h"/' clothe.c > clothe_demo.c

# Durees accelerees (en secondes)
sed -i \
  -e 's|^#define vitesse_sleep .*|#define vitesse_sleep (399.0f / 60)|' \
  -e 's|^#define vitesse_eat .*|#define vitesse_eat (399.0f / 90)|' \
  -e 's|^#define vitesse_happy .*|#define vitesse_happy (399.0f / 120)|' \
  -e 's|^#define vitesse_vie .*|#define vitesse_vie (245.0f / 180)|' \
  -e 's|^#define vitesse_progression_OUT .*|#define vitesse_progression_OUT (407.0f / 60)|' \
  -e 's|^#define Temps_cooldown .*|#define Temps_cooldown 30.0f|' \
  -e 's|^#define POMO_SECONDES_PAR_TOKEN .*|#define POMO_SECONDES_PAR_TOKEN 5|' \
  demo.h

# -include demo.h : tous les fichiers prennent les valeurs de demo
gcc -Wall -Wextra -include demo.h clothe_demo.c list.c OUT.c pommodoro.c productivity_pet_main.c shop.c demo.c -o demo.exe $(pkg-config --cflags --libs sdl3 sdl3-image sdl3-ttf) && ./demo.exe
