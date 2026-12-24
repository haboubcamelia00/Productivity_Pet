#include "variables.h"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

void ouvrir_shop()
{
    pop_up = SDL_CreateWindow("Shop :", 480, 400, 0);
    renderPopup = SDL_CreateRenderer(pop_up, NULL);
    shop_ouvert = 1;
}

void close_shop()
{
    SDL_DestroyRenderer(renderPopup);
    SDL_DestroyWindow(pop_up);
    pop_up = NULL;
    renderPopup = NULL;
    shop_ouvert = 0;
}

void dessin_shop()
{
    
}