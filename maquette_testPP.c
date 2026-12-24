#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

enum {
    WIDTH = 480, HEIGHT = 900, GARDEN_WIDTH = 1099, FOCUS_MS = 25 * 60 * 1000,
    WALK_MS = 2035 * 1000, JUMP_TRAVEL_MS = 288, JUMP_MS = 2 * JUMP_TRAVEL_MS + 180
};
typedef enum { HOME, POMODORO, GARDEN, TODO, SHOP, DRESS_UP, WALK_CONFIRM, WALK_DONE } Screen;
typedef struct {
    Screen screen;
    Uint64 focus_end;
    unsigned focus_points;
    float garden_scroll;
    Uint64 walk_end, jump_end;
} Game;

typedef enum {
    HOME_BG, GARDEN_BG, GARDEN_TILES, TIMER_ICON, TODO_ICON, SHOP_ICON,
    SLEEP_ICON, FOOD_ICON, CLOTHES_ICON, GARDEN_ICON, GARDEN_FOOT, GARDEN_FOREGROUND,
    BUNNY_RUN_1, BUNNY_RUN_2, BUNNY_RUN_3, BUNNY_RUN_4, BUNNY_RUN_5, BUNNY_JUMP,
    JUMP_IDLE, JUMP_PRESSED, WALK_BAR, WALK_CAP, WALK_FILL, WALK_QUIT, WALK_PROMPT,
    WALK_YES, WALK_NO, WALK_FINISHED, IMAGE_COUNT
} Image;

static const char *const image_files[IMAGE_COUNT] = {
    [HOME_BG] = "Background.png", [GARDEN_BG] = "out_fond.png", [GARDEN_TILES] = "outside.png",
    [TIMER_ICON] = "pomodoro_icone.png", [TODO_ICON] = "To_Do_List_Icone.png",
    [SHOP_ICON] = "Shop_Icone.png", [SLEEP_ICON] = "sleep_icone.png", [FOOD_ICON] = "feed_icone.png",
    [CLOTHES_ICON] = "clothe_icone.png", [GARDEN_ICON] = "outside_icone.png",
    [GARDEN_FOOT] = "out_fond2.png", [GARDEN_FOREGROUND] = "outside_forground.png",
    [BUNNY_RUN_1] = "bunny_run_1.png", [BUNNY_RUN_2] = "bunny_run_2.png",
    [BUNNY_RUN_3] = "bunny_run_3.png", [BUNNY_RUN_4] = "bunny_run_4.png",
    [BUNNY_RUN_5] = "bunny_run_5.png", [BUNNY_JUMP] = "Bunny_Jump.png",
    [JUMP_IDLE] = "jump_button_unclicked.png", [JUMP_PRESSED] = "jump_button_clicked.png",
    [WALK_BAR] = "Brre_de_pregres_vide.png", [WALK_CAP] = "progression_barre_rose.png",
    [WALK_FILL] = "progression_carre_rose.png", [WALK_QUIT] = "quitter_out.png",
    [WALK_PROMPT] = "verification_quiter.png", [WALK_YES] = "quitter_YES.png",
    [WALK_NO] = "quitter_NO.png", [WALK_FINISHED] = "promenade_finnie.png"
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
static const SDL_FRect jump_button = {205, 670, 70, 70};
static const SDL_FRect walk_quit = {320, 800, 120, 60};
static const SDL_FRect walk_yes = {100, 350, 100, 50};
static const SDL_FRect walk_no = {280, 350, 100, 50};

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
                if (game->screen == GARDEN) {
                    game->garden_scroll = 0;
                    game->walk_end = now + WALK_MS;
                    game->jump_end = 0;
                }
                break;
            }
        }
    } else if (game->screen == WALK_DONE) {
        if (click || key == SDLK_ESCAPE || key == SDLK_RETURN)
            game->screen = HOME;
    } else if (game->screen == WALK_CONFIRM) {
        if (key == SDLK_ESCAPE || key == SDLK_N || (click && SDL_PointInRectFloat(&mouse, &walk_no)))
            game->screen = GARDEN;
        else if (key == SDLK_Y || (click && SDL_PointInRectFloat(&mouse, &walk_yes)))
            game->screen = HOME;
    } else if (game->screen == GARDEN) {
        if (key == SDLK_ESCAPE || (click && (SDL_PointInRectFloat(&mouse, &back_button) ||
                                           SDL_PointInRectFloat(&mouse, &walk_quit))))
            game->screen = WALK_CONFIRM;
        else if (now >= game->jump_end && (key == SDLK_SPACE || (click && SDL_PointInRectFloat(&mouse, &jump_button))))
            game->jump_end = now + JUMP_MS;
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
    if ((game->screen == GARDEN || game->screen == WALK_CONFIRM) && now >= game->walk_end)
        game->screen = WALK_DONE;
    else if (game->screen == GARDEN)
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

static float bunny_y(const Game *game, Uint64 now)
{
    if (now >= game->jump_end)
        return 475.0f;
    const Uint64 remaining = game->jump_end - now;
    const Uint64 travel = SDL_min(SDL_min(remaining, JUMP_MS - remaining), JUMP_TRAVEL_MS);
    return 475.0f - 115.0f * travel / JUMP_TRAVEL_MS;
}

static void draw_garden(SDL_Renderer *renderer, SDL_Texture *const images[IMAGE_COUNT], const Game *game, Uint64 now)
{
    const SDL_FRect tiles[] = {
        {-game->garden_scroll, 260, GARDEN_WIDTH, 371},
        {GARDEN_WIDTH - game->garden_scroll, 260, GARDEN_WIDTH, 371}
    };
    SDL_RenderTexture(renderer, images[GARDEN_BG], NULL, &(SDL_FRect){0, 0, WIDTH, 260});
    SDL_RenderTexture(renderer, images[GARDEN_FOOT], NULL, &(SDL_FRect){0, 631, WIDTH, 269});
    for (size_t i = 0; i < SDL_arraysize(tiles); ++i)
        SDL_RenderTexture(renderer, images[GARDEN_TILES], NULL, &tiles[i]);

    const Uint64 elapsed = WALK_MS - (game->walk_end - now);
    const bool jumping = now < game->jump_end;
    const Image bunny = jumping ? BUNNY_JUMP : BUNNY_RUN_1 + (elapsed / 100) % 5;
    SDL_RenderTexture(renderer, images[bunny], NULL, &(SDL_FRect){190, bunny_y(game, now), 100, 100});
    for (size_t i = 0; i < SDL_arraysize(tiles); ++i)
        SDL_RenderTexture(renderer, images[GARDEN_FOREGROUND], NULL, &tiles[i]);

    const float progress = 407.0f * elapsed / WALK_MS;
    SDL_RenderTexture(renderer, images[WALK_BAR], NULL, &(SDL_FRect){25, 750, 430, 25});
    SDL_RenderTexture(renderer, images[WALK_FILL], NULL, &(SDL_FRect){32, 755, 5 + progress, 15});
    SDL_RenderTexture(renderer, images[WALK_CAP], NULL, &(SDL_FRect){28, 755, 15, 15});
    SDL_RenderTexture(renderer, images[WALK_CAP], NULL, &(SDL_FRect){28 + progress, 755, 15, 15});
    SDL_RenderTexture(renderer, images[jumping ? JUMP_PRESSED : JUMP_IDLE], NULL, &jump_button);
    SDL_RenderTexture(renderer, images[WALK_QUIT], NULL, &walk_quit);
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
        draw_garden(renderer, images, game, now);
    } else if (game->screen == WALK_CONFIRM) {
        SDL_RenderTexture(renderer, images[WALK_PROMPT], NULL, NULL);
        SDL_RenderTexture(renderer, images[WALK_YES], NULL, &walk_yes);
        SDL_RenderTexture(renderer, images[WALK_NO], NULL, &walk_no);
    } else if (game->screen == WALK_DONE) {
        SDL_RenderTexture(renderer, images[WALK_FINISHED], NULL, NULL);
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

    if (game->screen != HOME && game->screen != WALK_CONFIRM && game->screen != WALK_DONE)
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
