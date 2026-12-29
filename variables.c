#include <stdio.h>
#include "variables.h"
#include <SDL3_image/SDL_image.h>


int finni = 0, arreter_out = 0, run = 1, pomme_ouvert = 0,
    List_ouvert = 0, shop_ouvert = 0, out_ouvert = 0,
    clothe_ouvert = 0, promenade = 0, bunny_frame = 1, collected = 0,
    difficulte = 1, haut = 1, cool = 1, popup_cooldown = 0, caught = 0,
    vie = 1, mood = 0;
float bunny_timmer = 0.0f, T = Temps_cooldown;

SDL_Window *pop_up_out = NULL;
SDL_Renderer *render_pop_up_out = NULL;

SDL_FRect Fond_Acceuil = {0.0f, 0.0f, 480.0f, 900.0f},
          icone_shop = {410.0f, 225.0f, 60.0f, 60.0f},
          icone_pomodoro = {410.0f, 75.0f, 60.0f, 60.0f},
          icone_list = {410.0f, 150.0f, 60.0f, 60.0f},
          icone_sleep = {40.0f, 800.0f, 70.0f, 70.0f},
          icone_eat = {150.0f, 800.0f, 70.0f, 70.0f},
          icone_clothe = {260.0f, 800.0f, 70.0f, 70.0f},
          icone_out = {370.0f, 800.0f, 70.0f, 70.0f};

SDL_Window *pop_up = NULL;
SDL_Renderer *renderPopup = NULL;
SDL_Event event;

SDL_Texture *Forground_out_image = NULL, *Forground_out_DUPP_image = NULL, *Fond_OUT_image = NULL, *Fond_OUT_DUPP_image = NULL, *progression_rose_carre_OUT_Image = NULL,
            *progression_rose_OUT_fix_Image = NULL, *progression_rose_OUT_Image = NULL,
            *Barre_de_dvp_vide_bleu_OUT_Image = NULL, *Quitter_out_Image = NULL,
            *Fond_out_BG1__Image = NULL, *Fond_out_BG2__Image = NULL,
            *Message_arret_promenade_image = NULL, *quitter_NON_image = NULL,
            *quitter_YES_image = NULL, *finni_image = NULL, *bunny_walk_image[6],
            *button_jump_image[2] = {NULL, NULL}, *token_to_collect = NULL, *food_to_collect = NULL,
            *difficulte_image[6] = {NULL, NULL, NULL, NULL, NULL, NULL}, *cooldown_non_finni_image = NULL,
            *back_button_image = NULL, *Got_reward_out_image = NULL, *cercle_progression_barre_blanc = NULL,
            *carre_progression_barre_blanc = NULL, *coeur_vie_image[3] = {NULL, NULL, NULL}, *point_vie_fix_image[2] = {NULL, NULL},
            *carre_vie_image[2] = {NULL, NULL}, *point_vie_mv_image[2] = {NULL, NULL}, *bunny_acceuil_image[11] = {NULL},
            *icone_barre_happy_image[5] = {NULL};

TTF_Font *timmer_cooldown = NULL;

SDL_FRect progression_rose_rose_OUT = {32.0f, 755.0f, 5.0f, 15.0f},
          progression_rose_OUT_fix = {28.0f, 755.0f, 15.0f, 15.0f},
          progression_rose_OUT = {28.0f, 755.0f, 15.0f, 15.0f},
          Barre_de_dvp_vide_bleu_OUT = {25.0f, 750.0f, 430.0f, 25.0f},
          Quitter_out = {320.0f, 800.0f, 120.0f, 60.0f},
          Forground_out = {0.0f, 260.0f, 1099.0f, 371.0f},
          Forground_out_DUPP = {1099.0f, 260.0f, 1099.0f, 371.0f},
          Fond_out_BG1 = {0.0f, 0.0f, 480.0f, 260.0f},
          Fond_out_BG2 = {0.0f, 631.0f, 480.0f, 269.0f},
          Fond_out = {0.0f, 260.0f, 1099.0f, 371.0f},
          Fond_DUPP_out = {1099.0f, 260.0f, 1099.0f, 371.0f},
          Message_arret_promenade = {0.0f, 0.0f, 480.0f, 900.0f},
          quitter_NON = {280.0f, 400.0f, 100.0f, 50.0f},
          quitter_YES = {100.0f, 400.0f, 100.0f, 50.0f},
          finni_rec = {0.0f, 0.0f, 480.0f, 900.0f},
          bunny_walk = {190.0f, 475.0f, 100.0f, 100.0f},
          button_jump = {205.0f, 670.0f, 70.0f, 70.0f},
          to_collect_out = {900.0f, 400.0f, 30.0f, 30.0f},
          easy = {30.0f, 75.0f, 120.0f, 60.0f},
          medium = {180.0f, 75.0f, 120.0f, 60.0f},
          high = {330.0f, 75.0f, 120.0f, 60.0f},
          back_button = {20.0f, 20.5f, 30.0f, 30.0f},
          Got_reward_out = {90.0f, 150.0f, 300.0f, 77.0f},
          barre_progres_eat = {60.0f, 691.0f, 398.0f, 20.0f},
          barre_progres_sleep = {60.0f, 725.0f, 398.0f, 20.0f},
          barre_progres_happy = {60.0f, 755.0f, 398.0f, 20.0f},
          progression_BLANC_EAT_fix = {64.0f, 695.0f, 11.0f, 11.0f},
          progression_BLANC_SLEEP_fix = {64.0f, 729.0f, 11.0f, 11.0f},
          progression_BLANC_HAPPY_fix = {64.0f, 759.0f, 11.0f, 11.0f},
          progression_BLANC_EAT_mv = {443.0f, 695.0f, 11.0f, 11.0f},
          progression_BLANC_SLEEP_mv = {443.0f, 729.0f, 11.0f, 11.0f},
          progression_BLANC_HAPPY_mv = {443.0f, 759.0f, 11.0f, 11.0f},
          carre_BLANC_EAT_mv = {72.0f, 695.0f, 377.0f, 11.0f},
          carre_BLANC_SLEEP_mv = {72.0f, 729.0f, 377.0f, 11.0f},
          carre_BLANC_HAPPY_mv = {72.0f, 759.0f, 377.0f, 11.0f},
          icone_barre_eat = {10.0f, 677.0f, 35.0f, 35.0f},
          icone_barre_sleep = {10.0f, 709.0f, 35.0f, 35.0f},
          icone_barre_happy = {10.0f, 752.0f, 35.0f, 35.0f},
          barre_vie_vide = {200.0f, 20.0f, 260.0f, 20.0f},
          point_vie_fix = {203.0f, 24.0f, 11.0f, 11.0f},
          carre_vie = {206.0f, 24.0f, 245.0f, 11.0f},
          point_vie_mv = {445.0f, 24.0f, 11.0f, 11.0f},
          coeur_vie = {445.0f, 15.0f, 30.0f, 30.0f};
/*coeur = {203.0f, 24.0f, 15.0f, 15.0f},*/

void progression_barre(const float v_progression, int *progres, float dt)
{
    if ((progression_rose_OUT.x <= 435) && (*progres == 1))
    {
        progression_rose_rose_OUT.w += v_progression * dt;
        progression_rose_OUT.x += v_progression * dt;
    }
    else if ((progression_rose_OUT.x > 435))
    {
        progression_rose_rose_OUT.w = 5.0f;
        progression_rose_OUT.x = 28.0f;
        *progres = 0;
        finni = 1;
        demarer_cooldown();
    }
    else
    {
        *progres = 0;
    }
}

    void progression_barre_inverse (const float v_progression, float dt, SDL_FRect *progression_rose_OUT, SDL_FRect *progression_rose_rose_OUT)
    {
        if ((progression_rose_OUT->x >= 64))
    {
        progression_rose_rose_OUT->w -= v_progression * dt;
        progression_rose_OUT->x -= v_progression * dt;
    }
    else if ((progression_rose_OUT->x < 64))
    {
        progression_rose_rose_OUT->w = 5.0f;
        progression_rose_OUT->x = 64.0f;
    }
    }

    void progression_barre_Vie (const float v_progression, float dt, SDL_FRect *point_vie_fix, SDL_FRect *carre_mv, int *progres)
    {
        if ((point_vie_fix->x <= 445) && (*progres))
    {
        carre_mv->w -= v_progression * dt;
        carre_mv->x += v_progression * dt;
        point_vie_fix->x += v_progression * dt;
    }
    else
    {
        carre_mv->w = 2.0f;
        carre_mv->x = 447.0f;
        point_vie_fix->x = 445.0f;
        *progres = 0;
    }
    }

    void update_barre(SDL_FRect *progression_BLANC_HAPPY_mv, SDL_FRect *carre_BLANC_HAPPY_mv, float incrementation)
    {
        if ((progression_BLANC_HAPPY_mv->x +incrementation)<= 443)
        {
            progression_BLANC_HAPPY_mv->x += incrementation;
            carre_BLANC_HAPPY_mv->w += incrementation;
        }
        else
        {
            progression_BLANC_HAPPY_mv->x = 443;
            carre_BLANC_HAPPY_mv->w = 377;
        }
    }

    void update_barre_vie (SDL_FRect *point_mv, SDL_FRect *carre_mv, float incrementation, int *progres)
    {
    if(*progres == 0)
    {
        *progres = 1;
    }
    if (((point_mv->x +incrementation)<= 445))
    {
        carre_mv->w  += incrementation;
        point_mv->x += incrementation;
    }
    else if ((point_mv->x < 203))
    {
        carre_mv->w = 245.0f;
        carre_mv->x = 206.0f;
        point_mv->x = 445.0f;
    }
    else
    {
        carre_mv->w = 245.0f;
        carre_mv->x = 206.0f;
        point_mv->x = 445.0f;
    }
    }

    

          void promenade_finnie(SDL_FRect barre_progression, int finni)
          {
            if (pop_up_out) return;
            if ((barre_progression.w == 5.0f) && (finni == 1))
            {
                pop_up_out = SDL_CreateWindow("", 480, 900, SDL_WINDOW_BORDERLESS);
                render_pop_up_out = SDL_CreateRenderer(pop_up_out, NULL);
                finni_image = IMG_LoadTexture(render_pop_up_out, "images/promenade_finnie.png");
                SDL_RenderTexture(render_pop_up_out, finni_image, NULL, &finni_rec);
                SDL_RenderPresent(render_pop_up_out);
            }
          }

          void fermer_promenade_finnie (void)
          {
            SDL_DestroyTexture(finni_image);
            SDL_DestroyRenderer(render_pop_up_out);
            SDL_DestroyWindow(pop_up_out);
            pop_up_out = NULL;
            render_pop_up_out = NULL;
            finni = 0;
          }

          void demarer_cooldown(void)
          {
              T = Temps_cooldown;
              cool = 0;
          }

          void cooldown_non_finni(void)
          {
            if (pop_up_out || finni || arreter_out) return;
                pop_up_out = SDL_CreateWindow("", 480, 900, SDL_WINDOW_BORDERLESS);
                render_pop_up_out = SDL_CreateRenderer(pop_up_out, NULL);
                cooldown_non_finni_image = IMG_LoadTexture(render_pop_up_out, "images/cooldown_non_finni_out.png");
                SDL_RenderTexture(render_pop_up_out, cooldown_non_finni_image, NULL, &finni_rec);
                SDL_RenderPresent(render_pop_up_out);
                popup_cooldown = 1;
          }

          void fermer_cooldown_non_finni (void)
          {
            SDL_DestroyTexture(cooldown_non_finni_image);
            SDL_DestroyRenderer(render_pop_up_out);
            SDL_DestroyWindow(pop_up_out);
            cooldown_non_finni_image = NULL;
            pop_up_out = NULL;
            render_pop_up_out = NULL;
            popup_cooldown = 0;
          }

          void set_mood(int *mood, SDL_FRect rec)
          {
                if(rec.x >= 367.2)
                {
                    *mood = 0;
                }
                else if(rec.x >= 291.4)
                {
                    *mood = 1;
                }
                else if(rec.x >= 215.6)
                {
                    *mood = 2;
                }
                else if(rec.x >= 139.8)
                {
                    *mood = 3;
                }
                else
                {
                    *mood = 4;
                }
          }




          /*fonction de meriem*/
          void dessiner_texte(SDL_Renderer *r, float x, float y, float echelle, const char *t)
        {
            SDL_SetRenderScale(r, echelle, echelle);
            SDL_RenderDebugText(r, x / echelle, y / echelle, t);
            SDL_SetRenderScale(r, 1.0f, 1.0f);
        } 

        void play_sound(SDL_AudioStream *stream, const Uint8 *data, Uint32 len)
        {   
            SDL_ClearAudioStream(stream);
            SDL_PutAudioStreamData(stream, data, (int)len);
        }
        /*fin fct meriem*/
         void dessin_cooldown_popup(void)
         {
            if (!popup_cooldown || !render_pop_up_out) return;

            int temps = (T > 0.0f) ? (int)(T + 0.999f) : 0;
            char temps_affiche[16];
            snprintf(temps_affiche, sizeof(temps_affiche), "%d:%02d", temps / 60, temps % 60);

            SDL_RenderClear(render_pop_up_out);
            SDL_RenderTexture(render_pop_up_out, cooldown_non_finni_image, NULL, &finni_rec);
            SDL_SetRenderDrawColor(render_pop_up_out, 250, 242, 227, 255);
            dessiner_texte(render_pop_up_out, 240.0f, 538.0f, 3.0f, temps_affiche);

            SDL_RenderPresent(render_pop_up_out);
         }

         void TIMER_OUT(void)
         {
            if (finni || !renderPopup) return;

            float restant = (435.0f - progression_rose_OUT.x) / vitesse_progression_OUT;
            if (restant < 0.0f) restant = 0.0f;

            int temps = (int)(restant + 0.999f);
            char temps_affiche[16];
            snprintf(temps_affiche, sizeof(temps_affiche), "%d:%02d", temps / 60, temps % 60);

            SDL_SetRenderDrawColor(renderPopup, 222, 94, 207, 255);
            dessiner_texte(renderPopup, 10.0f, 825.0f, 5.0f, temps_affiche);

            SDL_RenderPresent(render_pop_up_out);
         }

         /*variables utilisees par meriem : */
         char texte[64];
         int   pomo_etat = POMO_REGLAGE;     /* POMO_REGLAGE, POMO_MARCHE ou POMO_PAUSE */
         char  pomo_saisie[2][3];            /* [0] = heures, [1] = minutes (2 chiffres + '\0') */
         int   pomo_len[2];                  /* nombre de chiffres tapés dans chaque champ */
         int   pomo_champ = 0;               /* champ actif : 0 = heures, 1 = minutes */
         int   pomo_duree_totale = 0;        /* durée choisie, en secondes */
         float pomo_reste = 0.0f;
         const float espace_bord_cpt_x = 10.0f; /* temps restant, en secondes */
                                    /* Mise en page de la fenêtre (480 x 680).
                                     * Le cercle du fond est centré en (240, 350), rayon intérieur environ 126. */
         const SDL_FRect pomo_zone_heures = {140.0f, 440.0f, 78.0f, 50.0f},
                         pomo_zone_minutes = {262.0f, 440.0f, 78.0f, 50.0f},
                         pomo_bouton_start = {140.0f, 725.0f, 200.0f, 55.0f},
                         pomo_bouton_reset = {140.0f, 800.0f, 200.0f, 55.0f},
                         cpt_food = {espace_bord_cpt_x, 20.0f, 40.0f, 40.0f},
                         cpt_tokens = {espace_bord_cpt_x, 60.0f, 40.0f, 40.0f};
         /* textures des fenêtres secondaires */
         SDL_Texture *lapin_Image = NULL,
                     *tokens_list_Image = NULL,            /* texture liée à renderLIST */
                         *tokens_pomodoro_Image = NULL,    /* texture liée à renderPOMME */
                             *fond_window_pomodoro = NULL; /* texture liée à renderPOMME */

        /*variables adam*/
         PetState mon_pet;