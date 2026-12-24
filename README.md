# Productivity Pet

A C17/SDL3 desktop pet prototype.

With a C compiler, pkg-config, SDL3, and SDL3_image installed:

```sh
./run.sh
```

Use `./run.sh --build-only` to compile without starting the app. VS Code's build task uses the same command.

At home, click an icon or use **P** (Pomodoro), **G** (garden), **T** (to-do), **S** (shop), or **D** (dress-up). Use **Back** or **Escape** to return home; **Escape** at home exits.

On the Pomodoro screen, use **Start focus**, **Enter**, or **Space** to start a 25-minute session. The timer keeps running while you visit other screens and awards one focus point when it finishes. The timer and points reset when the app closes.

In the garden, click the jump button or press **Space** to jump. **Back**, **Escape**, or the quit button asks before ending the walk. Click **Yes** or press **Y** to end it; click **No** or press **N** or **Escape** to resume. When the walk is complete, click or press **Enter** or **Escape** to return home.

To-do, shop, and dress-up are placeholders; feeding and sleeping are not implemented.

## Tests

Run from the same directory. The SDL dummy driver lets the tests run without a display.

```sh
cc -std=c17 -Wall -Wextra tests/game_test.c $(pkg-config --cflags --libs sdl3 sdl3-image) -o game-test
SDL_VIDEODRIVER=dummy SDL_RENDER_DRIVER=software ./game-test
```
