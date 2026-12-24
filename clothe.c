#include "variables.h"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

void ouvrir_clothe()
{
    pop_up = SDL_CreateWindow("DRESS-UP :", 480, 400, 0);
    renderPopup = SDL_CreateRenderer(pop_up, NULL);
    clothe_ouvert = 1;
}

void close_clothe()
{
    SDL_DestroyRenderer(renderPopup);
    SDL_DestroyWindow(pop_up);
    pop_up = NULL;
    renderPopup = NULL;
    clothe_ouvert = 0;
}

void dessin_clothe()
{
    
}