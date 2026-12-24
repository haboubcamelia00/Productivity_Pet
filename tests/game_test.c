#ifdef NDEBUG
#error "Build game_test.c without NDEBUG; its checks require assertions."
#endif

#include <assert.h>

#define SDL_MAIN_HANDLED
#define main productivity_pet_main
#include "../maquette_testPP.c"
#undef main

static void focus_finishes_once_while_visiting_the_garden(void)
{
    Game game = {0};
    const Uint64 started = 500;
    const Uint64 deadline = started + 25 * 60 * 1000;

    start_focus(&game, started);
    start_focus(&game, started + 1000);
    SDL_Event garden = {.key = {.type = SDL_EVENT_KEY_DOWN, .key = SDLK_G}};
    assert(handle_event(&game, &garden, started + 1000));
    update_game(&game, deadline - 1, 0.016f);
    assert(game.focus_points == 0);
    assert(game.focus_end == deadline);

    update_game(&game, deadline, 0.016f);
    update_game(&game, deadline + 1000, 0.016f);
    assert(game.screen == GARDEN);
    assert(game.focus_end == 0);
    assert(game.focus_points == 1);
}

static void restart_at_the_deadline_keeps_the_earned_point(void)
{
    Game game = {.screen = POMODORO};
    start_focus(&game, 500);
    const Uint64 deadline = 500 + FOCUS_MS;
    SDL_Event enter = {.key = {.type = SDL_EVENT_KEY_DOWN, .key = SDLK_RETURN}};

    assert(handle_event(&game, &enter, deadline));
    update_game(&game, deadline, 0);
    assert(game.focus_points == 1);
    assert(game.focus_end == deadline + FOCUS_MS);
}

static void a_walk_can_be_resumed_canceled_or_completed(void)
{
    Game game = {0};
    SDL_Event key = {.key = {.type = SDL_EVENT_KEY_DOWN, .key = SDLK_G}};
    assert(handle_event(&game, &key, 500));
    assert(game.screen == GARDEN);
    key.key.key = SDLK_ESCAPE;
    assert(handle_event(&game, &key, 1000));
    assert(game.screen == WALK_CONFIRM);
    assert(handle_event(&game, &key, 1500));
    assert(game.screen == GARDEN);
    update_game(&game, 1600, 1);
    assert(game.garden_scroll > 0);
    assert(handle_event(&game, &key, 1600));
    key.key.key = SDLK_Y;
    assert(handle_event(&game, &key, 1700));
    assert(game.screen == HOME);

    key.key.key = SDLK_G;
    assert(handle_event(&game, &key, 1800));
    assert(game.garden_scroll == 0 && game.walk_end == 1800 + WALK_MS);
    key.key.key = SDLK_ESCAPE;
    assert(handle_event(&game, &key, game.walk_end - 1));
    update_game(&game, game.walk_end - 1, 0);
    assert(game.screen == WALK_CONFIRM);
    update_game(&game, game.walk_end, 0);
    assert(game.screen == WALK_DONE);
    assert(handle_event(&game, &key, game.walk_end));
    assert(game.screen == HOME);
}

static void play_in_one_window(void)
{
    SDL_SetMainReady();
    assert(SDL_Init(SDL_INIT_VIDEO));
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    assert(SDL_CreateWindowAndRenderer("Test", WIDTH, HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer));
    assert(SDL_SetRenderLogicalPresentation(renderer, WIDTH, HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX));
    SDL_Texture *images[IMAGE_COUNT] = {0};
    assert(load_assets(renderer, images));

    Game game = {0};
    assert(draw_game(renderer, images, &game, 500));
    SDL_Event mouse = {.button = {.type = SDL_EVENT_MOUSE_BUTTON_DOWN,
                                  .windowID = SDL_GetWindowID(window),
                                  .button = SDL_BUTTON_LEFT, .x = 430, .y = 100}};
    assert(handle_event(&game, &mouse, 500));
    assert(game.screen == POMODORO);
    assert(draw_game(renderer, images, &game, 500));

    SDL_Event key = {.key = {.type = SDL_EVENT_KEY_DOWN, .key = SDLK_RETURN}};
    assert(handle_event(&game, &key, 500));
    assert(game.focus_end == 500 + FOCUS_MS);
    key.key.key = SDLK_ESCAPE;
    assert(handle_event(&game, &key, 600));
    assert(game.screen == HOME);

    mouse.button.x = 400;
    mouse.button.y = 825;
    assert(handle_event(&game, &mouse, 600));
    assert(game.screen == GARDEN);
    update_game(&game, 600, 8.0f);
    assert(game.garden_scroll == 101.0f);
    assert(draw_game(renderer, images, &game, 600));

    mouse.button.x = 240;
    mouse.button.y = 705;
    assert(handle_event(&game, &mouse, 620));
    assert(game.jump_end == 620 + JUMP_MS);
    assert(bunny_y(&game, 620 + JUMP_TRAVEL_MS) == 360.0f);
    assert(draw_game(renderer, images, &game, 620 + JUMP_TRAVEL_MS));
    assert(bunny_y(&game, game.jump_end) == 475.0f);

    mouse.button.x = 40;
    mouse.button.y = 40;
    assert(handle_event(&game, &mouse, 1500));
    assert(game.screen == WALK_CONFIRM);
    assert(draw_game(renderer, images, &game, 1500));
    mouse.button.x = 150;
    mouse.button.y = 375;
    assert(handle_event(&game, &mouse, 1600));
    assert(game.screen == HOME);

    mouse.button.x = 440;
    mouse.button.y = 250;
    assert(handle_event(&game, &mouse, 1700));
    assert(game.screen == SHOP);
    assert(draw_game(renderer, images, &game, 1700));
    assert(handle_event(&game, &key, 1800));
    assert(game.screen == HOME);

    assert(SDL_SetWindowSize(window, WIDTH + 160, HEIGHT));
    SDL_PumpEvents();
    mouse.button.x = 510;
    mouse.button.y = 100;
    assert(SDL_ConvertEventToRenderCoordinates(renderer, &mouse));
    assert(handle_event(&game, &mouse, 1900));
    assert(game.screen == POMODORO);

    assert(!handle_event(&game, &(SDL_Event){.type = SDL_EVENT_WINDOW_CLOSE_REQUESTED}, 1900));
    assert(!handle_event(&game, &(SDL_Event){.type = SDL_EVENT_QUIT}, 1900));
    int window_count;
    SDL_Window **windows = SDL_GetWindows(&window_count);
    assert(windows && window_count == 1 && windows[0] == window);
    SDL_free(windows);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main(void)
{
    focus_finishes_once_while_visiting_the_garden();
    restart_at_the_deadline_keeps_the_earned_point();
    a_walk_can_be_resumed_canceled_or_completed();
    play_in_one_window();
    puts("Focus timer, garden walk, and SDL navigation tests passed");
    return 0;
}
