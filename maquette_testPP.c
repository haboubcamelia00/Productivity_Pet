#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>


int main(int argc, char *argv[])
{
    /*Initialisation et detection d'erreures de demarage :*/
    
    if(!SDL_Init(SDL_INIT_VIDEO))
    {
        printf("erreur initialisation %s: \n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    const int windowW = 480, windowH = 900;

    SDL_Window *window = SDL_CreateWindow("", windowW, windowH, SDL_WINDOW_BORDERLESS);
    if(!window)
    {
        printf("erreur window : %s \n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *render = SDL_CreateRenderer(window, NULL);
    if(!render)
    {
        printf("erreur renderer : %s \n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    /*Variables boucle running : */

    const float vitesse = 150.0f, vitesse_progression_OUT = 0.2f ; /* pxl/sec */

    /* last saved */




    Uint64 avant = SDL_GetTicks();

    int run = 1, pomme_ouvert = 0, List_ouvert = 0, shop_ouvert = 0, out_ouvert = 0, clothe_ouvert = 0, promenade = 0;
    float espace_bord_icone_x = 410.0f;
    const SDL_FRect Fond_Acceuil = {0.0f, 0.0f, 480.0f, 900.0f}, icone_shop = {espace_bord_icone_x, 225.0f, 60.0f, 60.0f}, icone_pomodoro = {espace_bord_icone_x, 75.0f, 60.0f, 60.0f}, icone_list = {espace_bord_icone_x, 150.0f, 60.0f, 60.0f};
    SDL_FRect progression_rose_rose_OUT = {32.0f, 755.0f, 5.0f, 15.0f}, progression_rose_OUT_fix = {28.0f, 755.0f, 15.0f, 15.0f}, progression_rose_OUT = {28.0f, 755.0f, 15.0f, 15.0f}, Barre_de_dvp_vide_bleu_OUT = {25.0f, 750.0f, 430.0f, 25.0f}, Quitter_out = {320.0f, 800.0f, 120.0f, 60.0f}, Fond_out_BG1 = {0.0f, 0.0f, 480.0f, 260.0f}, Fond_out_BG2 = {0.0f, 631.0f, 480.0f, 269.0f}, Fond_out = {0.0f, 260.0f, 1099.0f, 371.0f}, Fond_DUPP_out = {1099.0f, 260.0f, 1099.0f, 371.0f}, icone_sleep = {40.0f, 800.0f, 70.0f, 70.0f}, icone_eat = {150.0f, 800.0f, 70.0f, 70.0f}, icone_clothe = {260.0f, 800.0f, 70.0f, 70.0f}, icone_out = {370.0f, 800.0f, 70.0f, 70.0f}, bandroll_scroll = {0.0f, 440.0f, 480.0f, 380.0f};
    SDL_SetRenderVSync(render, 1);

    SDL_Window *pop_up = NULL;
    SDL_Renderer *renderPopup = NULL;

    SDL_Texture *progression_rose_carre_OUT_Image = NULL, *progression_rose_OUT_fix_Image = NULL, *progression_rose_OUT_Image = NULL, *Barre_de_dvp_vide_bleu_OUT_Image = NULL, *Quitter_out_Image = NULL, *Fond_out_BG1__Image = NULL, *Fond_out_BG2__Image = NULL, *Fond_Acceuil_Image = IMG_LoadTexture(render, "background.png"), *Fond_OUT_image = NULL, *Fond_OUT_DUPP_image = NULL, *icone_to_do_list_Image = IMG_LoadTexture(render, "To_Do_List_Icone.png"), *Icone_shop_Image = IMG_LoadTexture(render, "Shop_Icone.png"), *Pomodoro_icone_Image = IMG_LoadTexture(render, "pomodoro_icone.png"), *separateur_image = IMG_LoadTexture(render, "separateur.png");
    SDL_Texture *icone_sleep_Image = IMG_LoadTexture(render, "sleep_icone.png"), *icone_eat_Image = IMG_LoadTexture(render, "feed_icone.png"), *icone_clothe_Image = IMG_LoadTexture(render, "clothe_icone.png"), *icone_out_Image = IMG_LoadTexture(render, "outside_icone.png"), *bandroll_scroll_Image = IMG_LoadTexture(render, "scroll_down.png");
    if (!Fond_Acceuil_Image || !icone_to_do_list_Image || !Pomodoro_icone_Image || !Icone_shop_Image || !icone_sleep_Image || !icone_eat_Image || !icone_clothe_Image || !icone_out_Image || !bandroll_scroll_Image )
    {
        printf("erreur texture : %s \n", SDL_GetError());
        SDL_DestroyRenderer(render);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    /*Boucle running : */

    while(run == 1)
    {
        /*1) Evenements : */

        SDL_Event event;
        while(SDL_PollEvent(&event))
        {
            /*Pour fermer avec la touche esc : */
            if ((event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) || ((event.type == SDL_EVENT_KEY_DOWN) && (event.key.key == SDLK_ESCAPE)))
            {
                /*Si la fenetre pomodoro/list/pop_up ouerte on la ferme dabord : */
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
                else
                {
                    /*Sinn on ferme la fenetre principale : */
                    run = 0;
                }
            }


            /*Associer les cliques a l'ouverture d'icones : */
            if ((event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) && (event.button.button == SDL_BUTTON_LEFT) && (event.button.windowID == SDL_GetWindowID(window)))
            {
                SDL_FPoint Souris = {event.button.x, event.button.y};
                if (SDL_PointInRectFloat(&Souris, &icone_pomodoro) && (pomme_ouvert == 0))
                {
                    pop_up = SDL_CreateWindow("Pommodoro :", 480, 900, SDL_WINDOW_BORDERLESS);
                    renderPopup = SDL_CreateRenderer(pop_up, NULL);
                    pomme_ouvert = 1;
                }

                if (SDL_PointInRectFloat(&Souris, &icone_list) && (List_ouvert == 0))
                {
                    pop_up = SDL_CreateWindow("TO-DO :", 400, 400, 0);
                    renderPopup = SDL_CreateRenderer(pop_up, NULL);
                    List_ouvert = 1;
                }

                if (SDL_PointInRectFloat(&Souris, &icone_shop) && (shop_ouvert == 0))
                {
                    pop_up = SDL_CreateWindow("Shop :", 400, 400, 0);
                    renderPopup = SDL_CreateRenderer(pop_up, NULL);
                    shop_ouvert = 1;
                }

                if (SDL_PointInRectFloat(&Souris, &icone_clothe) && (clothe_ouvert == 0))
                {
                    pop_up = SDL_CreateWindow("DRESS-UP :", 400, 400, 0);
                    renderPopup = SDL_CreateRenderer(pop_up, NULL);
                    clothe_ouvert = 1;
                }

                if (SDL_PointInRectFloat(&Souris, &icone_out) && (out_ouvert == 0))
                {
                    pop_up = SDL_CreateWindow("OUTSIDE :", 480, 900, SDL_WINDOW_BORDERLESS);
                    renderPopup = SDL_CreateRenderer(pop_up, NULL);
                    Fond_out_BG2__Image = IMG_LoadTexture(renderPopup, "out_fond2.png");
                    Fond_out_BG1__Image = IMG_LoadTexture(renderPopup, "out_fond.png");
                    Quitter_out_Image = IMG_LoadTexture(renderPopup, "quitter_out.png");
                    progression_rose_OUT_fix_Image = IMG_LoadTexture(renderPopup, "progression_barre_rose.png");
                    progression_rose_OUT_Image = IMG_LoadTexture(renderPopup, "progression_barre_rose.png");
                    progression_rose_carre_OUT_Image = IMG_LoadTexture(renderPopup, "progression_carre_rose.png");
                    Barre_de_dvp_vide_bleu_OUT_Image = IMG_LoadTexture(renderPopup, "Brre_de_pregres_vide.png");
                    Fond_OUT_image = IMG_LoadTexture(renderPopup, "outside.png");
                    Fond_OUT_DUPP_image = IMG_LoadTexture(renderPopup, "outside.png"); 
                    if(!Fond_OUT_image || !Fond_OUT_DUPP_image)
                    {
                        printf("erreur texture outside : %s \n", SDL_GetError());
                    }
                    out_ouvert = 1;
                    if(promenade == 0)
                    {
                        promenade = 1;
                    }
                    
                }
            }
        }



        /*4) Dessin de la page d'acceuil : */

        SDL_RenderTexture(render, Fond_Acceuil_Image, NULL, &Fond_Acceuil);

        SDL_RenderTexture(render, Icone_shop_Image, NULL, &icone_shop);
        SDL_RenderTexture(render, icone_to_do_list_Image, NULL, &icone_list);
        SDL_RenderTexture(render, Pomodoro_icone_Image, NULL, &icone_pomodoro);

        
        SDL_RenderTexture(render, icone_clothe_Image, NULL, &icone_clothe);
        SDL_RenderTexture(render, icone_eat_Image, NULL, &icone_eat);
        SDL_RenderTexture(render, icone_out_Image, NULL, &icone_out);
        SDL_RenderTexture(render, icone_sleep_Image, NULL, &icone_sleep);

        

        SDL_RenderPresent(render);

        Uint64 mtn = SDL_GetTicks();
        float dt = (mtn - avant)/1000.0f;
        avant = mtn;

        /*Exemple de dessin sur les fenetres d'icones : */
        if(pomme_ouvert)
        {
        SDL_SetRenderDrawColor(renderPopup, 200, 60, 60, 255);
        SDL_RenderClear(renderPopup);
        SDL_RenderPresent(renderPopup);
        }
        if(out_ouvert)
        {
        SDL_RenderTexture(renderPopup, Fond_out_BG2__Image, NULL, &Fond_out_BG2);
        SDL_RenderTexture(renderPopup, Fond_out_BG1__Image, NULL, &Fond_out_BG1);
        SDL_RenderTexture(renderPopup, Quitter_out_Image, NULL, &Quitter_out);
        SDL_RenderTexture(renderPopup, Barre_de_dvp_vide_bleu_OUT_Image, NULL, &Barre_de_dvp_vide_bleu_OUT);
        SDL_RenderTexture(renderPopup, progression_rose_OUT_Image, NULL, &progression_rose_OUT);
        SDL_RenderTexture(renderPopup, progression_rose_OUT_fix_Image, NULL, &progression_rose_OUT_fix);
        SDL_RenderTexture(renderPopup, progression_rose_carre_OUT_Image, NULL, &progression_rose_rose_OUT);
        SDL_RenderTexture(renderPopup, Fond_OUT_DUPP_image, NULL, &Fond_DUPP_out);
        SDL_RenderTexture(renderPopup, Fond_OUT_image, NULL, &Fond_out);
        SDL_RenderPresent(renderPopup);
        
        
        if (Fond_out.x >= -1099)
            {
                Fond_out.x -= vitesse * dt;
            }
        else if (Fond_out.x < -1099)
            {
                Fond_out.x = 0;
            }
        if (Fond_DUPP_out.x >= 0)
            {
                Fond_DUPP_out.x -= vitesse * dt;
            }
        else if (Fond_DUPP_out.x < 0)
            {
                Fond_DUPP_out.x = 1099;
            }
        }
        if ((progression_rose_OUT.x<=435) && (promenade == 1))
        {
            progression_rose_rose_OUT.w += vitesse_progression_OUT * dt;
            progression_rose_OUT.x += vitesse_progression_OUT * dt;
        }
        else
        {
            promenade = 0;
        }
    }
    

    



    /* ¤ Nettoyage : */

    SDL_DestroyTexture(Fond_Acceuil_Image);
    if(pomme_ouvert)
    {
        SDL_DestroyRenderer(renderPopup);
        SDL_DestroyWindow(pop_up);
    }
    if(List_ouvert)
    {
        SDL_DestroyRenderer(renderPopup);
        SDL_DestroyWindow(pop_up);
    }
    if(shop_ouvert)
    {
        SDL_DestroyRenderer(renderPopup);
        SDL_DestroyWindow(pop_up);
    }
    if(clothe_ouvert)
    {
        SDL_DestroyRenderer(renderPopup);
        SDL_DestroyWindow(pop_up);
    }
    if(out_ouvert)
    {
        SDL_DestroyTexture(Fond_OUT_image);
        SDL_DestroyRenderer(renderPopup);
        SDL_DestroyWindow(pop_up);
    }
    SDL_DestroyRenderer(render);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}