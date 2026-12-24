#include "variables.h"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

void ouvrir_list()
{
    pop_up = SDL_CreateWindow("TO-DO :", 480, 400, 0);
    renderPopup = SDL_CreateRenderer(pop_up, NULL);
    List_ouvert = 1;
}

void close_list()
{
    SDL_DestroyRenderer(renderPopup);
    SDL_DestroyWindow(pop_up);
    pop_up = NULL;
    renderPopup = NULL;
    List_ouvert = 0;
}

void dessin_list()
{
    
}