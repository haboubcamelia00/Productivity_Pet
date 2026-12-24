#include "variables.h"

SDL_Window *shop_window = NULL;
static SDL_Renderer *shop_renderer = NULL;

void ouvrir_shop(void)
{
    if (!SDL_CreateWindowAndRenderer("Shop :", 480, 400, 0, &shop_window, &shop_renderer))
    {
        fprintf(stderr, "erreur shop : %s\n", SDL_GetError());
        return;
    }
    SDL_SetRenderScale(shop_renderer, 2.0f, 2.0f);
}

void close_shop(void)
{
    SDL_DestroyRenderer(shop_renderer);
    SDL_DestroyWindow(shop_window);
    shop_renderer = NULL;
    shop_window = NULL;
}

void dessin_shop(void)
{
    SDL_SetRenderDrawColor(shop_renderer, 48, 33, 48, 255);
    SDL_RenderClear(shop_renderer);
    SDL_SetRenderDrawColor(shop_renderer, 255, 255, 255, 255);
    SDL_RenderDebugText(shop_renderer, 12.0f, 12.0f, "No items yet.");
    SDL_RenderPresent(shop_renderer);
}