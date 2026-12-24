/* From the repo root (Linux):
   gcc -Wall -Wextra *.c tests/shop_smoke.c $(pkg-config --cflags --libs sdl3 sdl3-image) \
       -Wl,--wrap=SDL_PollEvent,--wrap=SDL_RenderPresent -o "$TMPDIR/pet-shop-test"
   SDL_VIDEODRIVER=dummy SDL_RENDER_DRIVER=software "$TMPDIR/pet-shop-test"
*/
#include <SDL3/SDL.h>
#include <assert.h>
#include <string.h>

static bool shop_presented;

static SDL_WindowID find_window(const char *title)
{
    int count;
    SDL_Window **windows = SDL_GetWindows(&count);
    assert(windows);
    SDL_WindowID id = 0;
    for (int i = 0; i < count; ++i) {
        if (strcmp(SDL_GetWindowTitle(windows[i]), title) == 0)
            id = SDL_GetWindowID(windows[i]);
    }
    SDL_free(windows);
    return id;
}

bool __real_SDL_RenderPresent(SDL_Renderer *renderer);
bool __wrap_SDL_RenderPresent(SDL_Renderer *renderer)
{
    bool presented = __real_SDL_RenderPresent(renderer);
    if (SDL_GetRenderWindow(renderer) &&
        strcmp(SDL_GetWindowTitle(SDL_GetRenderWindow(renderer)), "Shop :") == 0)
        shop_presented = presented;
    return presented;
}

bool __wrap_SDL_PollEvent(SDL_Event *event)
{
    static int step;
    static bool event_sent;
    static SDL_WindowID home, shop, walk;
    event_sent = !event_sent;
    if (!event_sent) return false;

    if (step == 0 || step == 3) {
        home = find_window("");
        assert(home);
        shop_presented = false;
        *event = (SDL_Event){.button = {.type = SDL_EVENT_MOUSE_BUTTON_DOWN,
            .windowID = home, .button = SDL_BUTTON_LEFT, .x = 440, .y = 250}};
    } else if (step == 1 || step == 4) {
        shop = find_window("Shop :");
        assert(shop);
        assert(shop_presented);
        if (step == 4) {
            assert(find_window("OUTSIDE :") == walk);
            *event = (SDL_Event){.window = {.type = SDL_EVENT_WINDOW_CLOSE_REQUESTED,
                .windowID = shop}};
        } else {
            *event = (SDL_Event){.key = {.type = SDL_EVENT_KEY_DOWN,
                .windowID = shop, .key = SDLK_ESCAPE}};
        }
    } else if (step == 2) {
        assert(!SDL_GetWindowFromID(shop));
        *event = (SDL_Event){.button = {.type = SDL_EVENT_MOUSE_BUTTON_DOWN,
            .windowID = home, .button = SDL_BUTTON_LEFT, .x = 400, .y = 830}};
    } else if (step == 5) {
        assert(!SDL_GetWindowFromID(shop) && find_window("OUTSIDE :") == walk);
        assert(SDL_GetRenderer(SDL_GetWindowFromID(walk)));
        *event = (SDL_Event){.key = {.type = SDL_EVENT_KEY_DOWN,
            .windowID = walk, .key = SDLK_ESCAPE}};
    } else {
        assert(!SDL_GetWindowFromID(walk));
        *event = (SDL_Event){.key = {.type = SDL_EVENT_KEY_DOWN,
            .windowID = home, .key = SDLK_ESCAPE}};
    }
    if (step == 3) {
        walk = find_window("OUTSIDE :");
        assert(walk);
    }
    ++step;
    return true;
}
