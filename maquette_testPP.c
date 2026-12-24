#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

enum { WIDTH = 480, HEIGHT = 900, GARDEN_WIDTH = 1099, FOCUS_MS = 25 * 60 * 1000 };
typedef enum { HOME, POMODORO, GARDEN, TODO, SHOP, DRESS_UP } Screen;

typedef struct {
    Screen screen;
    Uint64 focus_end;
    unsigned focus_points;
    float garden_scroll;
} Game;

typedef enum {
    HOME_BG, GARDEN_BG, GARDEN_TILES, TIMER_ICON, TODO_ICON, SHOP_ICON,
    SLEEP_ICON, FOOD_ICON, CLOTHES_ICON, GARDEN_ICON, IMAGE_COUNT
} Image;

static const char *const image_files[IMAGE_COUNT] = {
    [HOME_BG] = "Background.png", [GARDEN_BG] = "out_fond.png", [GARDEN_TILES] = "outside.png",
    [TIMER_ICON] = "pomodoro_icone.png", [TODO_ICON] = "To_Do_List_Icone.png",
    [SHOP_ICON] = "Shop_Icone.png", [SLEEP_ICON] = "sleep_icone.png", [FOOD_ICON] = "feed_icone.png",
    [CLOTHES_ICON] = "clothe_icone.png", [GARDEN_ICON] = "outside_icone.png"
};

static const struct {
    Image image;
    SDL_FRect rect;
    Screen screen;
    SDL_Keycode key;
} home_icons[] = {
    {TIMER_ICON,   {410,  75, 60, 60}, POMODORO, SDLK_P},
    {TODO_ICON,    {410, 150, 60, 60}, TODO,     SDLK_T},
    {SHOP_ICON,    {410, 225, 60, 60}, SHOP,     SDLK_S},
    {SLEEP_ICON,   { 40, 800, 70, 70}, HOME,     0},
    {FOOD_ICON,    {150, 800, 70, 70}, HOME,     0},
    {CLOTHES_ICON, {260, 800, 70, 70}, DRESS_UP, SDLK_D},
    {GARDEN_ICON,  {370, 800, 70, 70}, GARDEN,   SDLK_G}
};

static const char *const screen_names[] = {
    [POMODORO] = "Pomodoro", [TODO] = "To-do", [SHOP] = "Shop", [DRESS_UP] = "Dress-up"
};
static const SDL_FRect back_button = {16, 16, 108, 48};
static const SDL_FRect focus_button = {32, 246, 208, 48};

static void finish_focus_if_due(Game *game, Uint64 now)
{
    if (game->focus_end && now >= game->focus_end) {
        game->focus_end = 0;
        ++game->focus_points;
    }
}

static void start_focus(Game *game, Uint64 now)
{
    finish_focus_if_due(game, now);
    if (!game->focus_end)
        game->focus_end = now + FOCUS_MS;
}

static bool handle_event(Game *game, const SDL_Event *event, Uint64 now)
{
    if (event->type == SDL_EVENT_QUIT || event->type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
        return false;

    SDL_Keycode key = 0;
    SDL_FPoint mouse;
    const bool click = event->type == SDL_EVENT_MOUSE_BUTTON_DOWN && event->button.button == SDL_BUTTON_LEFT;
    if (click)
        mouse = (SDL_FPoint){event->button.x, event->button.y};
    else if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat)
        key = event->key.key;
    else
        return true;

    if (game->screen == HOME) {
        if (key == SDLK_ESCAPE)
            return false;
        for (size_t i = 0; i < SDL_arraysize(home_icons); ++i) {
            if (home_icons[i].screen != HOME &&
                (key == home_icons[i].key || (click && SDL_PointInRectFloat(&mouse, &home_icons[i].rect)))) {
                game->screen = home_icons[i].screen;
                break;
            }
        }
    } else if (key == SDLK_ESCAPE || (click && SDL_PointInRectFloat(&mouse, &back_button))) {
        game->screen = HOME;
    } else if (game->screen == POMODORO &&
               (key == SDLK_RETURN || key == SDLK_SPACE || (click && SDL_PointInRectFloat(&mouse, &focus_button)))) {
        start_focus(game, now);
    }
    return true;
}

static void update_game(Game *game, Uint64 now, float dt)
{
    finish_focus_if_due(game, now);
    if (game->screen == GARDEN)
        game->garden_scroll = SDL_fmodf(game->garden_scroll + 150.0f * dt, GARDEN_WIDTH);
}

static bool load_assets(SDL_Renderer *renderer, SDL_Texture *images[IMAGE_COUNT])
{
    for (size_t i = 0; i < IMAGE_COUNT; ++i) {
        images[i] = IMG_LoadTexture(renderer, image_files[i]);
        if (!images[i]) {
            fprintf(stderr, "Could not load %s: %s\n", image_files[i], SDL_GetError());
            return false;
        }
    }
    return true;
}

static void draw_label(SDL_Renderer *renderer, float x, float y, float scale, const char *text)
{
    /* shortcut: ASCII prototype labels, switch to a real font for localization. */
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_SetRenderScale(renderer, scale, scale);
    SDL_RenderDebugText(renderer, x / scale, y / scale, text);
    SDL_SetRenderScale(renderer, 1, 1);
}

static void draw_button(SDL_Renderer *renderer, const SDL_FRect *rect, const char *text)
{
    SDL_SetRenderDrawColor(renderer, 25, 41, 61, 255);
    SDL_RenderFillRect(renderer, rect);
    draw_label(renderer, rect->x + 12, rect->y + 16, 2, text);
}

static bool draw_game(SDL_Renderer *renderer, SDL_Texture *const images[IMAGE_COUNT], const Game *game, Uint64 now)
{
    SDL_SetRenderDrawColor(renderer, 35, 49, 71, 255);
    SDL_RenderClear(renderer);

    if (game->screen == HOME) {
        SDL_RenderTexture(renderer, images[HOME_BG], NULL, NULL);
        for (size_t i = 0; i < SDL_arraysize(home_icons); ++i)
            SDL_RenderTexture(renderer, images[home_icons[i].image], NULL, &home_icons[i].rect);

        SDL_SetRenderDrawColor(renderer, 25, 41, 61, 255);
        SDL_RenderFillRect(renderer, &(SDL_FRect){0, 872, WIDTH, 28});
        char points[32];
        snprintf(points, sizeof points, "Pet focus points: %u", game->focus_points);
        draw_label(renderer, 16, 876, 1, points);
        draw_label(renderer, 16, 888, 1, "P Timer   G Garden   T To-do   S Shop   D Dress-up");
    } else if (game->screen == GARDEN) {
        SDL_RenderTexture(renderer, images[GARDEN_BG], NULL, NULL);
        SDL_FRect tile = {-game->garden_scroll, 200, GARDEN_WIDTH, 371};
        SDL_RenderTexture(renderer, images[GARDEN_TILES], NULL, &tile);
        tile.x += GARDEN_WIDTH;
        SDL_RenderTexture(renderer, images[GARDEN_TILES], NULL, &tile);
    } else {
        draw_label(renderer, 32, 112, 3, screen_names[game->screen]);
        if (game->screen == POMODORO) {
            const Uint64 ms = game->focus_end ? (game->focus_end > now ? game->focus_end - now : 0) : FOCUS_MS;
            const unsigned seconds = (unsigned)((ms + 999) / 1000);
            char time[16];
            snprintf(time, sizeof time, "%02u:%02u", seconds / 60, seconds % 60);
            draw_label(renderer, 32, 168, 6, time);
            if (!game->focus_end) {
                draw_button(renderer, &focus_button, "Start focus");
                if (game->focus_points)
                    draw_label(renderer, 32, 320, 2, "Session complete: +1 point");
            } else {
                draw_label(renderer, 32, 256, 2, "Focus in progress");
            }
        } else {
            draw_label(renderer, 32, 168, 2, "Not implemented yet");
        }
    }

    if (game->screen != HOME)
        draw_button(renderer, &back_button, "Back");
    return SDL_RenderPresent(renderer);
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Texture *images[IMAGE_COUNT] = {0};
    int status = 1;
    if (!SDL_CreateWindowAndRenderer("Productivity Pet", WIDTH, HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer) ||
        !SDL_SetRenderLogicalPresentation(renderer, WIDTH, HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        fprintf(stderr, "Could not set up the window: %s\n", SDL_GetError());
        goto cleanup;
    }
    if (!load_assets(renderer, images))
        goto cleanup;

    const bool vsync = SDL_SetRenderVSync(renderer, 1);
    Game game = {0};
    Uint64 previous = SDL_GetTicks();
    bool running = true;
    while (running) {
        const Uint64 now = SDL_GetTicks();
        SDL_Event event;
        while (running && SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && !SDL_ConvertEventToRenderCoordinates(renderer, &event))
                continue;
            running = handle_event(&game, &event, now);
        }
        if (!running)
            break;

        update_game(&game, now, (now - previous) / 1000.0f);
        previous = now;
        if (!draw_game(renderer, images, &game, now)) {
            fprintf(stderr, "Could not present a frame: %s\n", SDL_GetError());
            goto cleanup;
        }
        if (!vsync)
            SDL_Delay(16);
    }
    status = 0;

cleanup:
    if (renderer)
        SDL_DestroyRenderer(renderer);
    if (window)
        SDL_DestroyWindow(window);
    SDL_Quit();
    return status;
}
