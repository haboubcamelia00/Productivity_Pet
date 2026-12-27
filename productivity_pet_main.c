#include "variables.h"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>



int main(int argc, char *argv[])
{
    (void)argc; (void)argv;
    /*Initialisation de SDL3 et detection d'erreures de demarage :*/
    if(!SDL_Init(SDL_INIT_VIDEO))
    {
        printf("erreur initialisation %s: \n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_SetHint(SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH, "1");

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

    if (!TTF_Init())
    {
        printf("erreur TTF : %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    /*adam*/
    pet_init(&mon_pet);
    /*fin adam*/

    /*Variables : */
    Uint64 avant = SDL_GetTicks(); /*on doit prendre le temps avant que la boucle principale comemnce*/
    SDL_Texture *Fond_Acceuil_Image = IMG_LoadTexture(render_acceuil, "images/Background.png"),
                *icone_to_do_list_Image = IMG_LoadTexture(render_acceuil, "images/To_Do_List_Icone.png"),
                *Icone_shop_Image = IMG_LoadTexture(render_acceuil, "images/Shop_Icone.png"),
                *Pomodoro_icone_Image = IMG_LoadTexture(render_acceuil, "images/pomodoro_icone.png"),
                *icone_sleep_Image = IMG_LoadTexture(render_acceuil, "images/sleep_icone.png"),
                *icone_eat_Image = IMG_LoadTexture(render_acceuil, "images/feed_icone.png"),
                *icone_clothe_Image = IMG_LoadTexture(render_acceuil, "images/clothe_icone.png"),
                *icone_out_Image = IMG_LoadTexture(render_acceuil, "images/outside_icone.png");
    if (!Fond_Acceuil_Image || !icone_to_do_list_Image || !Pomodoro_icone_Image || !Icone_shop_Image || !icone_sleep_Image || !icone_eat_Image || !icone_clothe_Image || !icone_out_Image )
    {
        printf("erreur texture : %s \n", SDL_GetError());
        SDL_DestroyRenderer(render_acceuil);
        SDL_DestroyWindow(window_Acceuil);
        SDL_Quit();
        return 1;
    }
    

    /*Boucle principale du jeu : */
    SDL_SetRenderVSync(render_acceuil, 1);
    
    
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
                    close_POMME();
                }

                else if(List_ouvert && event.key.windowID == SDL_GetWindowID(pop_up))
                {
                    close_list();
                }

                else if(shop_ouvert && event.key.windowID == SDL_GetWindowID(pop_up))
                {
                    close_shop();
                }

                else if(clothe_ouvert && event.key.windowID == SDL_GetWindowID(pop_up))
                {
                    close_clothe();
                }

                else if(out_ouvert && event.key.windowID == SDL_GetWindowID(pop_up))
                {
                    close_out();
                }
                else if (event.key.windowID == SDL_GetWindowID(window_Acceuil))
                {
                    /*Sinn on ferme la fenetre principale : */
                    run = 0;
                }
            }
            if ((event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) && (event.button.button == SDL_BUTTON_LEFT) && (event.button.windowID == SDL_GetWindowID(window_Acceuil)))
            {
                SDL_FPoint Souris = {event.button.x, event.button.y};
                if (SDL_PointInRectFloat(&Souris, &icone_pomodoro) && (pomme_ouvert == 0) && !(pop_up))
                {
                    ouvrir_POMME();
                }

                if (SDL_PointInRectFloat(&Souris, &icone_out) && (out_ouvert == 0) && (cool) && !(pop_up))
                {
                    ouvrir_OUT();
                }
                else if (SDL_PointInRectFloat(&Souris, &icone_out) && (out_ouvert == 0) && !(cool) && !(finni))
                {
                    cooldown_non_finni();
                }

                if (SDL_PointInRectFloat(&Souris, &icone_list) && (List_ouvert == 0) && !(pop_up))
                {
                    ouvrir_list();
                }
                if (SDL_PointInRectFloat(&Souris, &icone_shop) && (shop_ouvert == 0) && !(pop_up))
                {
                    ouvrir_shop();
                }
                if (SDL_PointInRectFloat(&Souris, &icone_clothe) && (clothe_ouvert == 0) && !(pop_up))
                {
                    ouvrir_clothe();
                }
                if (SDL_PointInRectFloat(&Souris, &icone_eat))   pet_feed(&mon_pet);
                if (SDL_PointInRectFloat(&Souris, &icone_sleep)) pet_toggle_sleep(&mon_pet);
                
            }
            if ((event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) && (event.button.button == SDL_BUTTON_LEFT))
            {
                SDL_FPoint Souris = {event.button.x, event.button.y};
                if (SDL_PointInRectFloat(&Souris, &back_button) && (out_ouvert) && (promenade) && (event.button.windowID == SDL_GetWindowID(pop_up)))
                {
                    close_out();
                }
                if (SDL_PointInRectFloat(&Souris, &easy) && (out_ouvert) && (promenade) && (event.button.windowID == SDL_GetWindowID(pop_up)))
                {
                    difficulte = 1;
                }
                else if (SDL_PointInRectFloat(&Souris, &medium) && (out_ouvert) && (promenade) && (event.button.windowID == SDL_GetWindowID(pop_up)))
                {
                    difficulte = 2;
                }
                else if (SDL_PointInRectFloat(&Souris, &high) && (out_ouvert) && (promenade) && (event.button.windowID == SDL_GetWindowID(pop_up)))
                {
                    difficulte = 3;
                }

                if (SDL_PointInRectFloat(&Souris, &Quitter_out) && (out_ouvert) && (promenade) && (event.button.windowID == SDL_GetWindowID(pop_up)))
                {
                    confirmer_arret_open();
                }
                if (SDL_PointInRectFloat(&Souris, &quitter_NON) && (arreter_out) && (promenade) && (pop_up_out) && (event.button.windowID == SDL_GetWindowID(pop_up_out)))
                {
                    confirmer_arret_close();
                }
                if (SDL_PointInRectFloat(&Souris, &quitter_YES) && (arreter_out) && (event.button.windowID == SDL_GetWindowID(pop_up_out)))
                {
                    confirmer_arret_close();
                    promenade = 0;
                    close_out();
                }
                if (SDL_PointInRectFloat(&Souris, &finni_rec) && (finni) && (pop_up_out) && (event.button.windowID == SDL_GetWindowID(pop_up_out)))
                {
                    fermer_promenade_finnie();
                    promenade = 0;
                    if(out_ouvert) close_out();
                }
                if (SDL_PointInRectFloat(&Souris, &finni_rec) && (pop_up_out) && (popup_cooldown) && !(finni) && !(arreter_out) && (event.button.windowID == SDL_GetWindowID(pop_up_out)))
                {
                    fermer_cooldown_non_finni();
                }
                if (SDL_PointInRectFloat(&Souris, &button_jump) && (pop_up) && (promenade) && (event.button.windowID == SDL_GetWindowID(pop_up)))
                {
                   bunny_demander_saut();
                }
                if (clothe_ouvert && pop_up && event.button.windowID == SDL_GetWindowID(pop_up))
                {
                handle_click_dress_up(&mon_pet, Souris);
                }
            }
            if ((out_ouvert) && (promenade) && ((event.type == SDL_EVENT_KEY_DOWN) && (event.key.key == SDLK_SPACE)) && !event.key.repeat)
                {
                    bunny_demander_saut();
                }
            

        }

        /*Dessin acceuil : */
        SDL_RenderTexture(render_acceuil, Fond_Acceuil_Image, NULL, &Fond_Acceuil);

        pet_draw(render_acceuil, &mon_pet, 240.0f, 450.0f);

        SDL_RenderTexture(render_acceuil, Icone_shop_Image, NULL, &icone_shop);
        SDL_RenderTexture(render_acceuil, icone_to_do_list_Image, NULL, &icone_list);
        SDL_RenderTexture(render_acceuil, Pomodoro_icone_Image, NULL, &icone_pomodoro);

        
        SDL_RenderTexture(render_acceuil, icone_clothe_Image, NULL, &icone_clothe);
        SDL_RenderTexture(render_acceuil, icone_eat_Image, NULL, &icone_eat);
        SDL_RenderTexture(render_acceuil, icone_out_Image, NULL, &icone_out);
        SDL_RenderTexture(render_acceuil, icone_sleep_Image, NULL, &icone_sleep);

        pet_draw_hud_overlay(render_acceuil, &mon_pet, 480.0f, 900.0f);

        SDL_RenderPresent(render_acceuil);


        /*Dessin pop_up : */
        Uint64 mtn = SDL_GetTicks(); 
        float dt = (mtn - avant)/1000.0f;
        avant = mtn;

        if(pomme_ouvert)
        {
            dessin_POMME();
        }
        if((out_ouvert) && (cool))
        {
            dessin_out(dt);
            TIMER_OUT();
        }
        progression_barre(vitesse_progression_OUT, &promenade, dt);
        promenade_finnie(progression_rose_rose_OUT, finni);
        cooldown(dt);
        dessin_cooldown_popup();

        pet_update(&mon_pet, dt);
        if (clothe_ouvert)
        {
            dessin_clothe();
        }
        }

    
    /*Netoyage : */

    /* Textures de l'accueil : */
    SDL_DestroyTexture(Fond_Acceuil_Image);
    SDL_DestroyTexture(icone_to_do_list_Image);
    SDL_DestroyTexture(Icone_shop_Image);
    SDL_DestroyTexture(Pomodoro_icone_Image);
    SDL_DestroyTexture(icone_sleep_Image);
    SDL_DestroyTexture(icone_eat_Image);
    SDL_DestroyTexture(icone_clothe_Image);
    SDL_DestroyTexture(icone_out_Image);

    if (out_ouvert)    close_out();
    if (pomme_ouvert)  close_POMME();
    if (List_ouvert)   close_list();
    if (shop_ouvert)   close_shop();
    if (clothe_ouvert) close_clothe();
    if (arreter_out)   confirmer_arret_close();
    else if (pop_up_out) fermer_promenade_finnie();

    /* Fenetre principale : */
    SDL_DestroyRenderer(render_acceuil);
    SDL_DestroyWindow(window_Acceuil);
    TTF_Quit();
    SDL_Quit();

    return 0;
}