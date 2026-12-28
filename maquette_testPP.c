#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "play_sound.h"
#include "dessiner_texte.h"
#include "pomodoro.h"
#include "to_do_list.h"

typedef struct
{
    int heurs;
    int  mins;
} temps;
int main(int argc, char *argv[])
{
    /*Initialisation et detection d'erreures de demarage :*/
    setvbuf(stdout, NULL, _IONBF, 0);
    if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
    {
        printf("erreur initialisation %s: \n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    const int windowW = 480, windowH = 900;

    SDL_Window *window = SDL_CreateWindow("Maquette :", windowW, windowH, SDL_WINDOW_BORDERLESS);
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
    /*Initialisation et detection d'erreures liees aux son  */
    SDL_AudioSpec wav_spec1;
    Uint8 *wav_data1 = NULL;
    Uint32 wav_len1 = 0;
    SDL_AudioSpec wav_spec2;
    Uint8 *wav_data2 = NULL;
    Uint32 wav_len2 = 0;

    if (!SDL_LoadWAV("ui.wav", &wav_spec1, &wav_data1, &wav_len1)) {
        SDL_Log("Impossible de charger ui.wav : %s", SDL_GetError());
        return 1;
    }
    if (!SDL_LoadWAV("money-sound.wav", &wav_spec2, &wav_data2, &wav_len2)) {
        SDL_Log("Impossible de charger money-sound.wav : %s", SDL_GetError());
        return 1;
    }

    SDL_AudioStream *stream1 = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &wav_spec1, NULL, NULL);
    if (!stream1) {
        printf("erreur audio : %s\n", SDL_GetError());
        return 1;
    }
    SDL_ResumeAudioStreamDevice(stream1);
    SDL_AudioStream *stream2 = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &wav_spec2, NULL, NULL);
    if (!stream2) {
        printf("erreur audio : %s\n", SDL_GetError());
        return 1;
    }
    SDL_ResumeAudioStreamDevice(stream2);
    /*Variables boucle running : */

    int run = 1, pomme_ouvert = 0, List_ouvert = 0, shop_ouvert = 0;
    int nourriture = 0, tokens = 0;
    char texte[64];
    float espace_bord_icone_x = 410.0f;
    float espace_bord_cpt_x = 10.0f;
    const SDL_FRect Fond_Acceuil = {0.0f, 0.0f, 480.0f, 900.0f},
                    icone_shop = {espace_bord_icone_x, 225.0f, 50.0f, 50.0f},
                    icone_pomodoro = {espace_bord_icone_x, 75.0f, 50.0f, 50.0f},
                    icone_list = {espace_bord_icone_x, 150.0f, 50.0f, 50.0f},
                    cpt_food = {espace_bord_cpt_x, 20.0f, 40.0f, 40.0f},
                    cpt_tokens = {espace_bord_cpt_x, 60.0f, 40.0f, 40.0f};

    /* textures des fenêtres secondaires */
    SDL_Texture *lapin_Image = NULL;
    SDL_Texture *tokens_list_Image = NULL;   /* texture liée à renderLIST */
    SDL_Texture *tokens_pomodoro_Image = NULL;   /* texture liée à renderPOMME */
    SDL_Texture *fond_window_pomodoro = NULL; /* texture liée à renderPOMME */

    /* état de la to-do liste (voir todo.c) et du pomodoro (voir pomodoro.c) */
    todo_init();
    pomodoro_init();

    Uint64 avant = SDL_GetTicks();
    SDL_SetRenderVSync(render, 1);

    SDL_Window *POMMODORO = NULL, *LIST = NULL, *SHOP = NULL;
    SDL_Renderer *renderPOMME = NULL, *renderLIST = NULL, *renderSHOP = NULL;
    SDL_Texture *Fond_Acceuil_Image = IMG_LoadTexture(render, "images/prototype_background.png"),
                *icone_to_do_list_Image = IMG_LoadTexture(render, "images/To_Do_List_Icone.png"),
                *Icone_Shop_Image = IMG_LoadTexture(render, "images/Shop_Icone.png"),
                *Pomodoro_icone_Image = IMG_LoadTexture(render, "images/pomodoro_icone.png"),
                *separateur_image = IMG_LoadTexture(render, "images/separateur.png"),
                *cpt_food_Image = IMG_LoadTexture(render, "images/cpt_food_Image.png"),
                *cpt_tokens_Image = IMG_LoadTexture(render, "images/cpt_tokens_Image.png");
    if (!Fond_Acceuil_Image || !icone_to_do_list_Image || !Pomodoro_icone_Image || !Icone_Shop_Image || !cpt_food_Image || !cpt_tokens_Image)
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
            /* --------------------------------------------------------------
             * on sépare "quitter" et "fermer une fenêtre"
             * -------------------------------------------------------------- */
            Uint32 id_fermer = 0;
            if (event.type == SDL_EVENT_QUIT)
            {
                run = 0;
            }
            if ((event.type == SDL_EVENT_KEY_DOWN) && (event.key.key == SDLK_ESCAPE))
            {
                id_fermer = event.key.windowID;
            }
            if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)      /* clic sur la croix */
            {
                id_fermer = event.window.windowID;
            }

            if (id_fermer != 0)
            {
                if(pomme_ouvert && id_fermer == SDL_GetWindowID(POMMODORO))
                {
                    SDL_StopTextInput(POMMODORO);
                    if (fond_window_pomodoro) { SDL_DestroyTexture(fond_window_pomodoro); fond_window_pomodoro = NULL; }
                    if (tokens_pomodoro_Image) { SDL_DestroyTexture(tokens_pomodoro_Image); tokens_pomodoro_Image = NULL; }
                    SDL_DestroyRenderer(renderPOMME);
                    SDL_DestroyWindow(POMMODORO);
                    POMMODORO = NULL;
                    renderPOMME = NULL;
                    pomme_ouvert = 0;
                }
                else if(List_ouvert && id_fermer == SDL_GetWindowID(LIST))
                {
                    /* fermeture de la fenêtre TO-DO.
                     * On arrête la saisie et on détruit tout ce qui lui appartient.
                     * Les tâches restent dans todo.c et les tokens dans main :
                     * rien n'est perdu si on rouvre la fenêtre. */
                    SDL_StopTextInput(LIST);
                    if (lapin_Image) { SDL_DestroyTexture(lapin_Image); lapin_Image = NULL; }
                    if (tokens_list_Image) { SDL_DestroyTexture(tokens_list_Image); tokens_list_Image = NULL; }
                    SDL_DestroyRenderer(renderLIST);
                    SDL_DestroyWindow(LIST);
                    LIST = NULL;
                    renderLIST = NULL;
                    List_ouvert = 0;
                }
                else if(shop_ouvert && id_fermer == SDL_GetWindowID(SHOP))
                {
                    SDL_DestroyRenderer(renderSHOP);
                    SDL_DestroyWindow(SHOP);
                    SHOP = NULL;
                    renderSHOP = NULL;
                    shop_ouvert = 0;
                }
                else if(id_fermer == SDL_GetWindowID(window))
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
                    POMMODORO = SDL_CreateWindow("Pommodoro :", 480, 900, 0);
                    renderPOMME = SDL_CreateRenderer(POMMODORO, NULL);
                    if ( POMMODORO && renderPOMME)
                    {
                        SDL_StartTextInput(POMMODORO);
                        fond_window_pomodoro = IMG_LoadTexture(renderPOMME, "images/pomodoro_fond.png");
                        tokens_pomodoro_Image = IMG_LoadTexture(renderPOMME, "images/cpt_tokens_Image.png");
                        play_sound(stream1, wav_data1, wav_len1);
                        pomme_ouvert = 1;
                        if (!fond_window_pomodoro) printf("erreur fond pomodoro : %s\n", SDL_GetError());
                    }
                    else
                    {
                        printf("erreur fenetre POMODORO : %s\n", SDL_GetError());
                        if (renderPOMME) SDL_DestroyRenderer(renderPOMME);
                        if (POMMODORO) SDL_DestroyWindow(POMMODORO);
                        POMMODORO = NULL;
                        renderPOMME = NULL;
                    }

                }

                if (SDL_PointInRectFloat(&Souris, &icone_list) && (List_ouvert == 0))
                {
                    /* ouverture de la fenêtre TO-DO + activation de la saisie */
                    LIST = SDL_CreateWindow("TO-DO :", 480, 680, 0);
                    renderLIST = SDL_CreateRenderer(LIST, NULL);
                    if (LIST && renderLIST)
                    {
                        SDL_StartTextInput(LIST);
                        lapin_Image = IMG_LoadTexture(renderLIST, "images/rabbit.png");
                        tokens_list_Image = IMG_LoadTexture(renderLIST, "images/cpt_tokens_Image.png");
                        play_sound(stream1, wav_data1, wav_len1);
                        List_ouvert = 1;
                    }
                    else
                    {
                        printf("erreur fenetre TO-DO : %s\n", SDL_GetError());
                        if (renderLIST) SDL_DestroyRenderer(renderLIST);
                        if (LIST) SDL_DestroyWindow(LIST);
                        LIST = NULL;
                        renderLIST = NULL;
                    }
                }

                if (SDL_PointInRectFloat(&Souris, &icone_shop) && (shop_ouvert == 0))
                {
                    SHOP = SDL_CreateWindow("SHOP :", 400, 400, 0);
                    renderSHOP = SDL_CreateRenderer(SHOP, NULL);
                    play_sound(stream1, wav_data1, wav_len1);
                    shop_ouvert = 1;
                }
            }

            /* ==============================================================
             * EVENEMENTS DE LA FENETRE to_do_list
             * ============================================================== */
            if (List_ouvert)
            {
                int gagnes_todo = todo_evenement(event, SDL_GetWindowID(LIST));
                if (gagnes_todo > 0)
                {
                    tokens += gagnes_todo;
                    play_sound(stream2, wav_data2, wav_len2);
                }
            }

            /* ==============================================================
             * EVENEMENTS DE LA FENETRE pomodoro
             * ============================================================== */
            if (pomme_ouvert)
            {
                pomodoro_evenement(event, SDL_GetWindowID(POMMODORO));
            }
        }

        /* ajout de la tâche (Entrée ou bouton), une seule fois par image */
        if (List_ouvert)
        {
            todo_maj();
        }



        /*Temps : */

        Uint64 mtn = SDL_GetTicks();
        float dt = (mtn - avant)/1000.0f;
        avant = mtn;

        /* chrono du pomodoro : avance même si la fenêtre est fermée */
        int gagnes = pomodoro_maj(dt);
        if (gagnes > 0)
        {
            tokens += gagnes;
            play_sound(stream2, wav_data2, wav_len2);
        }



        /* Dessin de la page d'acceuil : */
        SDL_RenderTexture(render, Fond_Acceuil_Image, NULL, &Fond_Acceuil);
        SDL_RenderTexture(render, Icone_Shop_Image, NULL, &icone_shop);
        SDL_RenderTexture(render, icone_to_do_list_Image, NULL, &icone_list);
        SDL_RenderTexture(render, Pomodoro_icone_Image, NULL, &icone_pomodoro);
        SDL_RenderTexture(render, cpt_food_Image, NULL, &cpt_food);
        SDL_RenderTexture(render, cpt_tokens_Image, NULL, &cpt_tokens);
        SDL_SetRenderDrawColor(render, 100, 100, 200, 255);   /* couleur du texte  */
        SDL_SetRenderScale(render, 2.0f, 2.0f);               /* agrandit le texte x2 */
        SDL_snprintf(texte, sizeof(texte), " : %d", nourriture);
        SDL_RenderDebugText(render, 30.0f, 20.0f, texte);

        SDL_snprintf(texte, sizeof(texte), " : %d", tokens);
        SDL_RenderDebugText(render, 30.0f, 40.0f, texte);
        SDL_SetRenderScale(render, 1.0f, 1.0f);               /* remet l'échelle normale */

        SDL_RenderPresent(render);

        /* ==============================================================
         *  DESSIN DE LA FENETRE TO-DO (chaque image)
         * ============================================================== */
        if(List_ouvert)
        {
            todo_dessiner(renderLIST, tokens, lapin_Image, tokens_list_Image);
            SDL_RenderPresent(renderLIST);
        }
        /* ==============================================================
         *  DESSIN DE LA FENETRE pomodoro
         * ============================================================== */
        if (pomme_ouvert)
        {
            pomodoro_dessiner(renderPOMME, fond_window_pomodoro);
            /* icône tokens (texture propre à renderPOMME) */
            if (tokens_pomodoro_Image)
            {
                float tw, th;
                SDL_GetTextureSize(tokens_pomodoro_Image, &tw, &th);
                SDL_FRect tokens_r = {30.0f, 19.0f, tw * 30.0f / th, 30.0f};
                SDL_RenderTexture(renderPOMME, tokens_pomodoro_Image, NULL, &tokens_r);
            }
            SDL_RenderPresent(renderPOMME);
        }
    }

    /* ¤ Nettoyage : */
    SDL_DestroyAudioStream(stream1);
    SDL_free(wav_data1);
    SDL_DestroyAudioStream(stream2);
    SDL_free(wav_data2);
    SDL_DestroyTexture(Fond_Acceuil_Image);
    if(pomme_ouvert)
    {
        SDL_StopTextInput(POMMODORO);
        if (fond_window_pomodoro) { SDL_DestroyTexture(fond_window_pomodoro);
            fond_window_pomodoro = NULL;
        };
        if (tokens_pomodoro_Image) SDL_DestroyTexture(tokens_pomodoro_Image);
        SDL_DestroyRenderer(renderPOMME);
        SDL_DestroyWindow(POMMODORO);
    }
    if(List_ouvert)
    {
        /*  même nettoyage qu'à la fermeture de la fenêtre */
        SDL_StopTextInput(LIST);
        if (lapin_Image) SDL_DestroyTexture(lapin_Image);
        if (tokens_list_Image) SDL_DestroyTexture(tokens_list_Image);
        SDL_DestroyRenderer(renderLIST);
        SDL_DestroyWindow(LIST);
    }
    if(shop_ouvert)
    {
        SDL_DestroyRenderer(renderSHOP);
        SDL_DestroyWindow(SHOP);
    }
    SDL_DestroyRenderer(render);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}