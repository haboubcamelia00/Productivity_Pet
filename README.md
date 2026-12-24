# Productivity Pet

A C17/SDL3 desktop pet prototype. Run from the checkout so the app can find its PNG assets.

With a C compiler, pkg-config, SDL3, and SDL3_image installed:

```sh
cc -std=c17 -Wall -Wextra maquette_testPP.c $(pkg-config --cflags --libs sdl3 sdl3-image) -o productivity-pet
./productivity-pet
```

Click the icons or use **P** (Pomodoro), **G** (garden), **T** (to-do), **S** (shop), and **D** (dress-up). On the Pomodoro screen, use **Start focus**, **Enter**, or **Space** to start a 25-minute session. The timer keeps running while you visit other screens and awards one focus point when it finishes. The timer and points reset when the app closes. Use **Back** or **Escape** to return home; **Escape** at home exits.

To-do, shop, and dress-up are placeholders; feeding and sleeping are not implemented. The bundled `maquette_testPP.exe` is from the original prototype, not this build.

## Tests

Run from the same directory. The SDL dummy driver lets the tests run without a display.

```sh
cc -std=c17 -Wall -Wextra tests/game_test.c $(pkg-config --cflags --libs sdl3 sdl3-image) -o game-test
SDL_VIDEODRIVER=dummy SDL_RENDER_DRIVER=software ./game-test
```
