#include "variables.h"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

void ouvrir_POMME()
{
    pop_up = SDL_CreateWindow("Pommodoro :", 480, 900, SDL_WINDOW_BORDERLESS);
    renderPopup = SDL_CreateRenderer(pop_up, NULL);
    pomme_ouvert = 1;
}

void dessin_POMME()
{
    SDL_SetRenderDrawColor(renderPopup, 200, 60, 60, 255);
    SDL_RenderClear(renderPopup);
    SDL_RenderPresent(renderPopup);
}

void close_POMME()
{
    SDL_DestroyRenderer(renderPopup);
    SDL_DestroyWindow(pop_up);
    pop_up = NULL;
    renderPopup = NULL;
    pomme_ouvert = 0;
}