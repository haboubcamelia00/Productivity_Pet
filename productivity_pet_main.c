#include "variables.h"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>


/* Claude (IA, Anthropic) a ete utilise dans ce projet comme aide
   au debogage et a proposé des corrections de fonctions, dont des parties 
   ou la logique a ete intégrées après adaptation et test. */

/*camelia*/

int main(int argc, char *argv[])
{
    (void)argc; (void)argv;
    /*Initialisation de SDL3 et detection d'erreures de demarage :*/
    setvbuf(stdout, NULL, _IONBF, 0);
    if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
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

    /*meriem*/
    /*Initialisation et detection d'erreures liees aux son  */
    SDL_AudioSpec wav_spec1;
    Uint8 *wav_data1 = NULL;
    Uint32 wav_len1 = 0;
    SDL_AudioSpec wav_spec2;
    Uint8 *wav_data2 = NULL;
    Uint32 wav_len2 = 0;
    SDL_AudioSpec wav_spec3;
    Uint8 *wav_data3 = NULL;
    Uint32 wav_len3 = 0;
    SDL_AudioSpec wav_spec4;
    Uint8 *wav_data4 = NULL;
    Uint32 wav_len4 = 0;
    static int tokens = 0;
    
    if (!SDL_LoadWAV("sons/ui.wav", &wav_spec1, &wav_data1, &wav_len1)) {
        SDL_Log("Impossible de charger ui.wav : %s", SDL_GetError());
        return 1;
    }
    if (!SDL_LoadWAV("sons/money-sound.wav", &wav_spec2, &wav_data2, &wav_len2)) {
        SDL_Log("Impossible de charger money-sound.wav : %s", SDL_GetError());
        return 1;
    }
    if (!SDL_LoadWAV("sons/jump_sound.wav", &wav_spec3, &wav_data3, &wav_len3)) {
        SDL_Log("Impossible de charger jump_sound.wav : %s", SDL_GetError());
        return 1;
    }
    if (!SDL_LoadWAV("sons/switch_sound.wav", &wav_spec4, &wav_data4, &wav_len4)) {
        SDL_Log("Impossible de charger switch_sound.wav : %s", SDL_GetError());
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
    SDL_AudioStream *stream3 = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &wav_spec3, NULL, NULL);
    if (!stream3) {
        printf("erreur audio : %s\n", SDL_GetError());
        return 1;
    }
    SDL_ResumeAudioStreamDevice(stream3);
    SDL_AudioStream *stream4 = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &wav_spec4, NULL, NULL);
    if (!stream4) {
        printf("erreur audio : %s\n", SDL_GetError());
        return 1;
    }
    SDL_ResumeAudioStreamDevice(stream4);
    /*fin meriem*/

    /*Variables : */
    Uint64 avant = SDL_GetTicks(); /*on doit prendre le temps avant que la boucle principale comemnce*/
    SDL_Texture *Fond_Acceuil_Image = IMG_LoadTexture(render_acceuil, "images/Background.png"),
                *icone_to_do_list_Image = IMG_LoadTexture(render_acceuil, "images/To_Do_List_Icone.png"),
                *Icone_shop_Image = IMG_LoadTexture(render_acceuil, "images/Shop_Icone.png"),
                *Pomodoro_icone_Image = IMG_LoadTexture(render_acceuil, "images/pomodoro_icone.png"),
                *icone_sleep_Image = IMG_LoadTexture(render_acceuil, "images/sleep_icone.png"),
                *icone_eat_Image = IMG_LoadTexture(render_acceuil, "images/feed_icone.png"),
                *icone_clothe_Image = IMG_LoadTexture(render_acceuil, "images/clothe_icone.png"),
                *icone_out_Image = IMG_LoadTexture(render_acceuil, "images/outside_icone.png"),
                *barre_fixe = IMG_LoadTexture(render_acceuil, "images/Brre_de_pregres_vide.png"),
                *point_blanc_fixe = IMG_LoadTexture(render_acceuil, "images/progression_barre_blanc.png"),
                *point_blanc_mv = IMG_LoadTexture(render_acceuil, "images/progression_barre_blanc.png"),
                *carre_progression_barre_blanc = IMG_LoadTexture(render_acceuil, "images/progression_carre_blanc.png"),
                *icone_barre_eat_image = IMG_LoadTexture(render_acceuil, "images/Satiety_bar.png"),
                *icone_barre_sleep_image = IMG_LoadTexture(render_acceuil, "images/icone_sleep_barre.png"),
                *barre_vie_vide_image = IMG_LoadTexture(render_acceuil, "images/Brre_de_pregres_vide.png"),
                /*images meriem dan acceuil*/
                *cpt_food_Image = IMG_LoadTexture(render_acceuil, "images/food.png"),
                *cpt_tokens_Image = IMG_LoadTexture(render_acceuil, "images/tokens.png");
                /*fin*/

    coeur_vie_image[0] = IMG_LoadTexture(render_acceuil, "images/coeur0.png");
    coeur_vie_image[1] = IMG_LoadTexture(render_acceuil, "images/coeur1.png");
    coeur_vie_image[2] = IMG_LoadTexture(render_acceuil, "images/coeur1.png");
    point_vie_fix_image[0] = IMG_LoadTexture(render_acceuil, "images/progression_barre_rouge.png");
    carre_vie_image[0] = IMG_LoadTexture(render_acceuil, "images/progression_carre_rouge.png");
    point_vie_mv_image[0] = IMG_LoadTexture(render_acceuil, "images/progression_barre_rouge.png");
    point_vie_fix_image[1] = IMG_LoadTexture(render_acceuil, "images/progression_barre_gris.png");
    carre_vie_image[1] = IMG_LoadTexture(render_acceuil, "images/progression_carre_gris.png");
    point_vie_mv_image[1] = IMG_LoadTexture(render_acceuil, "images/progression_barre_gris.png");
    icone_barre_happy_image[0] = IMG_LoadTexture(render_acceuil, "images/MOOD_1.png");
    icone_barre_happy_image[1] = IMG_LoadTexture(render_acceuil, "images/MOOD_2.png");
    icone_barre_happy_image[2] = IMG_LoadTexture(render_acceuil, "images/MOOD_3.png");
    icone_barre_happy_image[3] = IMG_LoadTexture(render_acceuil, "images/MOOD_4.png");
    icone_barre_happy_image[4] = IMG_LoadTexture(render_acceuil, "images/MOOD_5.png");

    if (!Fond_Acceuil_Image || !icone_to_do_list_Image || !Pomodoro_icone_Image || !Icone_shop_Image || !icone_sleep_Image || !icone_eat_Image || !icone_clothe_Image || !icone_out_Image)
    {
        printf("erreur texture : %s \n", SDL_GetError());
        SDL_DestroyRenderer(render_acceuil);
        SDL_DestroyWindow(window_Acceuil);
        SDL_Quit();
        return 1;
    }
    
    

    /*Boucle principale du jeu : */

/*meriem*/
    /* état de la to-do liste (voir todo.c) et du pomodoro (voir pomodoro.c) */
    todo_init();
    pomodoro_init();
/*fin meriem*/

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
                /*associer click a ouverture d'icone/ travail de licone en qst*/
                SDL_FPoint Souris = {event.button.x, event.button.y};
                if (SDL_PointInRectFloat(&Souris, &icone_pomodoro) && (pomme_ouvert == 0) && (pop_up == NULL))
                {
                    ouvrir_POMME(stream1, wav_data1, wav_len1);
                    update_barre_vie(&point_vie_fix, &carre_vie, 15, &vie);
                }

                if (SDL_PointInRectFloat(&Souris, &icone_out) && (out_ouvert == 0) && (cool) && (pop_up == NULL))
                {
                    ouvrir_OUT();
                    play_sound(stream1, wav_data1, wav_len1);
                    update_barre(&progression_BLANC_HAPPY_mv, &carre_BLANC_HAPPY_mv, 130.0f);
                    update_barre_vie(&point_vie_fix, &carre_vie, 10, &vie);
                }
                else if (SDL_PointInRectFloat(&Souris, &icone_out) && (out_ouvert == 0) && !(cool) && !(finni))
                {
                    cooldown_non_finni();
                }

                if (SDL_PointInRectFloat(&Souris, &icone_list) && (List_ouvert == 0) && (pop_up == NULL))
                {
                    ouvrir_list( stream1, wav_data1, wav_len1);
                    update_barre_vie(&point_vie_fix, &carre_vie, 6, &vie);
                }
                if (SDL_PointInRectFloat(&Souris, &icone_shop) && (shop_ouvert == 0) && (pop_up == NULL))
                {
                    /*naoufal*/
                    ouvrir_shop();
                    /*fin*/
                    play_sound(stream1, wav_data1, wav_len1);
                    update_barre_vie(&point_vie_fix, &carre_vie, 1, &vie);
                }
                if (SDL_PointInRectFloat(&Souris, &icone_clothe) && (clothe_ouvert == 0) && (pop_up == NULL))
                {
                    /*adam*/
                    ouvrir_clothe();
                    /*fin*/
                    play_sound(stream1, wav_data1, wav_len1);
                    update_barre_vie(&point_vie_fix, &carre_vie, 1, &vie);
                }
                if (SDL_PointInRectFloat(&Souris, &icone_eat))   
                {
                    int nourriture_avant = mon_pet.food_count;
                    pet_feed(&mon_pet);
                    if (mon_pet.food_count < nourriture_avant)
                    {
                        /*meriem*/
                        play_sound(stream1, wav_data1, wav_len1);
                        /*fin*/
                        update_barre(&progression_BLANC_EAT_mv, &carre_BLANC_EAT_mv, 130.0f);
                        update_barre(&progression_BLANC_HAPPY_mv, &carre_BLANC_HAPPY_mv, 50.0f);
                        update_barre_vie(&point_vie_fix, &carre_vie, 80, &vie);
                    }
                }
                if (SDL_PointInRectFloat(&Souris, &icone_sleep)) 
                {
                    /*adam*/
                    pet_toggle_sleep(&mon_pet);
                    /*fin*/

                    /*meriem*/
                    play_sound(stream1, wav_data1, wav_len1);
                    /*fin*/
                    update_barre(&progression_BLANC_SLEEP_mv, &carre_BLANC_SLEEP_mv, 130.0f);
                    update_barre(&progression_BLANC_HAPPY_mv, &carre_BLANC_HAPPY_mv, 130.0f);
                    update_barre_vie(&point_vie_fix, &carre_vie, 5, &vie);
                }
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
                    /*meriem*/
                    play_sound(stream4, wav_data4, wav_len4);
                    /*fin*/
                }
                else if (SDL_PointInRectFloat(&Souris, &medium) && (out_ouvert) && (promenade) && (event.button.windowID == SDL_GetWindowID(pop_up)))
                {
                    difficulte = 2;
                    /*meriem*/
                    play_sound(stream4, wav_data4, wav_len4);
                    /*fin*/
                }
                else if (SDL_PointInRectFloat(&Souris, &high) && (out_ouvert) && (promenade) && (event.button.windowID == SDL_GetWindowID(pop_up)))
                {
                    difficulte = 3;
                    /*meriem*/
                    play_sound(stream4, wav_data4, wav_len4);
                    /*fin*/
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
                if (SDL_PointInRectFloat(&Souris, &button_jump) && (pop_up) && (out_ouvert) && (promenade) && (event.button.windowID == SDL_GetWindowID(pop_up)))
                {
                   bunny_demander_saut();
                   /*meriem*/
                   play_sound(stream3, wav_data3, wav_len3);
                   /*fin*/
                }
                if (clothe_ouvert && pop_up && event.button.windowID == SDL_GetWindowID(pop_up))
                {
                    /*adam*/
                handle_click_dress_up(&mon_pet, Souris);
                /*fin*/
                }
                if (pomme_ouvert && event.button.windowID == SDL_GetWindowID(pop_up) && SDL_PointInRectFloat(&Souris, &back_button))
                {
                    close_POMME();
                }
            }
            if ((out_ouvert) && (promenade) && ((event.type == SDL_EVENT_KEY_DOWN) && (event.key.key == SDLK_SPACE)) && !event.key.repeat)
                {
                    bunny_demander_saut();
                    /*adam*/
                    play_sound(stream3, wav_data3, wav_len3);
                    /*fin*/
                }

            
            if (List_ouvert)
            {
                int gagnes_todo = todo_evenement(event, SDL_GetWindowID(pop_up));
                if (gagnes_todo > 0)
                {
                tokens += gagnes_todo;
                /*meriem*/
                play_sound(stream2, wav_data2, wav_len2);
                }
                todo_maj();
                
            }
            if (pomme_ouvert)
            {
                pomodoro_evenement(event, SDL_GetWindowID(pop_up));
            }
            if (shop_ouvert) shop_evenement(&event, &tokens);
            /*fin*/

        }

        /*Dessin acceuil : */
        SDL_RenderTexture(render_acceuil, Fond_Acceuil_Image, NULL, &Fond_Acceuil);

        /*adam*/
        pet_draw(render_acceuil, &mon_pet, 240.0f, 550.0f);
        /*fin*/

        SDL_RenderTexture(render_acceuil, Icone_shop_Image, NULL, &icone_shop);
        SDL_RenderTexture(render_acceuil, icone_to_do_list_Image, NULL, &icone_list);
        SDL_RenderTexture(render_acceuil, Pomodoro_icone_Image, NULL, &icone_pomodoro);

        SDL_RenderTexture(render_acceuil, barre_fixe, NULL, &barre_progres_eat);
        SDL_RenderTexture(render_acceuil, barre_fixe, NULL, &barre_progres_sleep);
        SDL_RenderTexture(render_acceuil, barre_fixe, NULL, &barre_progres_happy);
        SDL_RenderTexture(render_acceuil, point_blanc_fixe, NULL, &progression_BLANC_EAT_fix);
        SDL_RenderTexture(render_acceuil, point_blanc_fixe, NULL, &progression_BLANC_SLEEP_fix);
        SDL_RenderTexture(render_acceuil, point_blanc_fixe, NULL, &progression_BLANC_HAPPY_fix);
        SDL_RenderTexture(render_acceuil, point_blanc_mv, NULL, &progression_BLANC_EAT_mv);
        SDL_RenderTexture(render_acceuil, point_blanc_mv, NULL, &progression_BLANC_SLEEP_mv);
        SDL_RenderTexture(render_acceuil, point_blanc_mv, NULL, &progression_BLANC_HAPPY_mv);
        SDL_RenderTexture(render_acceuil, carre_progression_barre_blanc, NULL, &carre_BLANC_EAT_mv);
        SDL_RenderTexture(render_acceuil, carre_progression_barre_blanc, NULL, &carre_BLANC_SLEEP_mv);
        SDL_RenderTexture(render_acceuil, carre_progression_barre_blanc, NULL, &carre_BLANC_HAPPY_mv);

        SDL_RenderTexture(render_acceuil,  barre_vie_vide_image, NULL, &barre_vie_vide);
        if(vie == 1)
        {
            SDL_RenderTexture(render_acceuil,  point_vie_fix_image[0], NULL, &point_vie_fix);
            SDL_RenderTexture(render_acceuil,  point_vie_mv_image[0], NULL, &point_vie_mv);
            SDL_RenderTexture(render_acceuil,  carre_vie_image[0], NULL, &carre_vie);
            SDL_RenderTexture(render_acceuil,  coeur_vie_image[1], NULL, &coeur_vie);
        }
        else
        {
            SDL_RenderTexture(render_acceuil,  point_vie_fix_image[1], NULL, &point_vie_fix);
            SDL_RenderTexture(render_acceuil,  point_vie_mv_image[1], NULL, &point_vie_mv);
            SDL_RenderTexture(render_acceuil,  carre_vie_image[1], NULL, &carre_vie);
            SDL_RenderTexture(render_acceuil,  coeur_vie_image[0], NULL, &coeur_vie);
        }
        
        SDL_RenderTexture(render_acceuil, icone_clothe_Image, NULL, &icone_clothe);
        SDL_RenderTexture(render_acceuil, icone_eat_Image, NULL, &icone_eat);
        SDL_RenderTexture(render_acceuil, icone_out_Image, NULL, &icone_out);
        SDL_RenderTexture(render_acceuil, icone_sleep_Image, NULL, &icone_sleep);

        SDL_RenderTexture(render_acceuil, icone_barre_eat_image, NULL, &icone_barre_eat);
        set_mood(&mood, progression_BLANC_HAPPY_mv);   /*barre de mood diviee en 5*/
        SDL_RenderTexture(render_acceuil, icone_barre_happy_image[mood], NULL, &icone_barre_happy);
        SDL_RenderTexture(render_acceuil, icone_barre_sleep_image, NULL, &icone_barre_sleep);

        /*meriem*/
        SDL_RenderTexture(render_acceuil, cpt_food_Image, NULL, &cpt_food);
        SDL_RenderTexture(render_acceuil, cpt_tokens_Image, NULL, &cpt_tokens);
        SDL_SetRenderDrawColor(render_acceuil, 100, 100, 200, 255);
        SDL_SetRenderScale(render_acceuil, 2.0f, 2.0f);
        SDL_snprintf(texte, sizeof(texte), " : %d", mon_pet.food_count);
        SDL_RenderDebugText(render_acceuil, 30.0f, 20.0f, texte);
        SDL_snprintf(texte, sizeof(texte), " : %d", tokens);
        SDL_RenderDebugText(render_acceuil, 30.0f, 40.0f, texte);
        SDL_SetRenderScale(render_acceuil, 1.0f, 1.0f);
        /*fin*/

        /*adam*/
        pet_draw_hud_overlay(render_acceuil, &mon_pet, 480.0f, 900.0f);
        /*fin*/

        SDL_RenderPresent(render_acceuil);

        /*source : reddit, adapte*/
        /*Dessin pop_up : */
        Uint64 mtn = SDL_GetTicks(); 
        float dt = (mtn - avant)/1000.0f;
        avant = mtn;


        progression_barre_inverse(vitesse_eat, dt, &progression_BLANC_EAT_mv, &carre_BLANC_EAT_mv);
        progression_barre_inverse(vitesse_sleep, dt, &progression_BLANC_SLEEP_mv, &carre_BLANC_SLEEP_mv);
        progression_barre_inverse(vitesse_happy, dt, &progression_BLANC_HAPPY_mv, &carre_BLANC_HAPPY_mv);
        if (vie && (point_vie_fix.x == 445.0f))
        {
            point_vie_fix.x = 203.0f;
            carre_vie.x = 208.0f;
            carre_vie.w = 245.0f;
        }
        progression_barre_Vie(vitesse_vie, dt, &point_vie_fix, &carre_vie, &vie);

        /*naoufal*/
        if (shop_ouvert) dessin_shop();
        /*fin*/

        /*meriem*/
        if (List_ouvert)
        {
            todo_dessiner(renderPopup, tokens, lapin_Image, tokens_list_Image);
            SDL_RenderPresent(renderPopup);
        }
        if (pomme_ouvert)
        {
            pomodoro_dessiner(renderPopup, fond_window_pomodoro);
            if (tokens_pomodoro_Image)
            {
                SDL_SetRenderDrawColor(renderPopup, 0, 0, 0, 255);
                float tw, th;
                SDL_GetTextureSize(tokens_pomodoro_Image, &tw, &th);
                SDL_FRect tokens_r = {320.0f, 19.0f, tw * 30.0f / th, 30.0f};
                SDL_RenderTexture(renderPopup, tokens_pomodoro_Image, NULL, &tokens_r);
                SDL_snprintf(texte, sizeof(texte), ": %d", tokens);
                dessiner_texte(renderPopup, 370.0f, 25.0f, 2.0f, texte);
            }
            SDL_RenderPresent(renderPopup);
            /*fin*/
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

        /*adam*/
        pet_update(&mon_pet, dt);
        if (clothe_ouvert)
        {
            dessin_clothe();
        }
        /*fin adam*/

        /*meriem*/
        int gagnes = pomodoro_maj(dt);
        if (gagnes > 0)
        {
            tokens += gagnes;
            play_sound(stream2, wav_data2, wav_len2);
        }
        }
        /*fin*/
        

    
    /*Netoyage : */


    SDL_DestroyTexture(Fond_Acceuil_Image);
    SDL_DestroyTexture(icone_to_do_list_Image);
    SDL_DestroyTexture(Icone_shop_Image);
    SDL_DestroyTexture(Pomodoro_icone_Image);
    SDL_DestroyTexture(icone_sleep_Image);
    SDL_DestroyTexture(icone_eat_Image);
    SDL_DestroyTexture(icone_clothe_Image);
    SDL_DestroyTexture(icone_out_Image);

    SDL_DestroyTexture(cpt_food_Image);
    SDL_DestroyTexture(cpt_tokens_Image);

    if (out_ouvert)    close_out();
    if (pomme_ouvert)  close_POMME();
    if (List_ouvert)   close_list();
    if (shop_ouvert)   close_shop();
    if (clothe_ouvert) close_clothe();
    if (arreter_out)   confirmer_arret_close();
    else if (pop_up_out) fermer_promenade_finnie();
    

    

    SDL_DestroyAudioStream(stream1);
    SDL_DestroyAudioStream(stream2);
    SDL_DestroyAudioStream(stream3);
    SDL_DestroyAudioStream(stream4);
    SDL_free(wav_data1);
    SDL_free(wav_data2);
    SDL_free(wav_data3);
    SDL_free(wav_data4);
    
  
    SDL_DestroyRenderer(render_acceuil);
    SDL_DestroyWindow(window_Acceuil);
    TTF_Quit();
    SDL_Quit();

    return 0;
}