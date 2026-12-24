#include "acceuil.h"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>


/* camelia */
int main(int argc, char *argv[])
{
    /*Initialisation de SDL3 et detection d'erreures de demarage :*/
    if(!SDL_Init(SDL_INIT_VIDEO))
    {
        printf("erreur initialisation %s: \n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    /*Ouverture de la fenetre principale 480 X 900 et du renderer associé : */
    SDL_Window *window_Acceuil = SDL_CreateWindow("", 480, 900, SDL_WINDOW_BORDERLESS);
    if(!window_Acceuil)
    {
        printf("erreur window : %s \n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_Renderer *render_acceuil = SDL_CreateRenderer(window_Acceuil, NULL);
    if(!render_acceuil)
    {
        printf("erreur renderer : %s \n", SDL_GetError());
        SDL_DestroyWindow(window_Acceuil);
        SDL_Quit();
        return 1;
    }

    /*Variables : */
    SDL_Texture *Fond_Acceuil_Image = IMG_LoadTexture(render_acceuil, "background.png"), *icone_to_do_list_Image = IMG_LoadTexture(render_acceuil, "To_Do_List_Icone.png"), *Icone_shop_Image = IMG_LoadTexture(render_acceuil, "Shop_Icone.png"), *Pomodoro_icone_Image = IMG_LoadTexture(render_acceuil, "pomodoro_icone.png"), *icone_sleep_Image = IMG_LoadTexture(render_acceuil, "sleep_icone.png"), *icone_eat_Image = IMG_LoadTexture(render_acceuil, "feed_icone.png"), *icone_clothe_Image = IMG_LoadTexture(render_acceuil, "clothe_icone.png"), *icone_out_Image = IMG_LoadTexture(render_acceuil, "outside_icone.png");
    if (!Fond_Acceuil_Image || !icone_to_do_list_Image || !Pomodoro_icone_Image || !Icone_shop_Image || !icone_sleep_Image || !icone_eat_Image || !icone_clothe_Image || !icone_out_Image )
    {
        printf("erreur texture : %s \n", SDL_GetError());
        SDL_DestroyRenderer(render_acceuil);
        SDL_DestroyWindow(window_Acceuil);
        SDL_Quit();
        return 1;
    }
    
    /*Boucle principale du jeu : */
    while(run == 1)
    {
        while(SDL_PollEvent(&event))
        {
            /*Pour fermer avec la touche esc ou X : */
            if ((event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) || ((event.type == SDL_EVENT_KEY_DOWN) && (event.key.key == SDLK_ESCAPE)))
            {
                /*Si la fenetre pomodoro/list/shop ouerte on la ferme dabord : */
                if(pomme_ouvert && event.key.windowID == SDL_GetWindowID(pop_up))
                {
                    SDL_DestroyRenderer(renderPopup);
                    SDL_DestroyWindow(pop_up);
                    pop_up = NULL;
                    renderPopup = NULL;
                    pomme_ouvert = 0;
                }

                else if(List_ouvert && event.key.windowID == SDL_GetWindowID(pop_up))
                {
                    SDL_DestroyRenderer(renderPopup);
                    SDL_DestroyWindow(pop_up);
                    pop_up = NULL;
                    renderPopup = NULL;
                    List_ouvert = 0;
                }

                else if(shop_ouvert && event.key.windowID == SDL_GetWindowID(pop_up))
                {
                    SDL_DestroyRenderer(renderPopup);
                    SDL_DestroyWindow(pop_up);
                    pop_up = NULL;
                    renderPopup = NULL;
                    shop_ouvert = 0;
                }

                else if(clothe_ouvert && event.key.windowID == SDL_GetWindowID(pop_up))
                {
                    SDL_DestroyRenderer(renderPopup);
                    SDL_DestroyWindow(pop_up);
                    pop_up = NULL;
                    renderPopup = NULL;
                    clothe_ouvert = 0;
                }

                else if(out_ouvert && event.key.windowID == SDL_GetWindowID(pop_up))
                {
                    SDL_DestroyTexture(Fond_OUT_image);
                    SDL_DestroyTexture(Quitter_out_Image);
                    SDL_DestroyTexture(progression_rose_carre_OUT_Image);
                    SDL_DestroyTexture(progression_rose_OUT_Image);
                    SDL_DestroyTexture(progression_rose_OUT_fix_Image);
                    SDL_DestroyTexture(Barre_de_dvp_vide_bleu_OUT_Image);
                    SDL_DestroyTexture(Fond_OUT_DUPP_image);
                    SDL_DestroyTexture(Fond_out_BG1__Image);
                    SDL_DestroyTexture(Fond_out_BG2__Image);
                    Fond_OUT_image = NULL;
                    Quitter_out_Image = NULL;
                    progression_rose_OUT_Image = NULL;
                    progression_rose_OUT_fix_Image = NULL;
                    Barre_de_dvp_vide_bleu_OUT_Image = NULL;
                    Fond_OUT_DUPP_image = NULL;
                    Fond_out_BG1__Image = NULL;
                    Fond_out_BG2__Image = NULL;
                    SDL_DestroyRenderer(renderPopup);
                    SDL_DestroyWindow(pop_up);
                    pop_up = NULL;
                    renderPopup = NULL;
                    out_ouvert = 0;
                }
                else if (event.key.windowID == SDL_GetWindowID(window_Acceuil))
                {
                    /*Sinn on ferme la fenetre principale : */
                    run = 0;
                }
            }
        }

        /*Dessin acceuil : */
        SDL_RenderTexture(render_acceuil, Fond_Acceuil_Image, NULL, &Fond_Acceuil);

        SDL_RenderTexture(render_acceuil, Icone_shop_Image, NULL, &icone_shop);
        SDL_RenderTexture(render_acceuil, icone_to_do_list_Image, NULL, &icone_list);
        SDL_RenderTexture(render_acceuil, Pomodoro_icone_Image, NULL, &icone_pomodoro);

        
        SDL_RenderTexture(render_acceuil, icone_clothe_Image, NULL, &icone_clothe);
        SDL_RenderTexture(render_acceuil, icone_eat_Image, NULL, &icone_eat);
        SDL_RenderTexture(render_acceuil, icone_out_Image, NULL, &icone_out);
        SDL_RenderTexture(render_acceuil, icone_sleep_Image, NULL, &icone_sleep);

        
        SDL_RenderPresent(render_acceuil);
    }

    /*Netoyage : */

    SDL_DestroyTexture(Fond_Acceuil_Image);
    SDL_DestroyRenderer(render_acceuil);
    SDL_DestroyWindow(window_Acceuil);
    SDL_Quit();
}