#include "variables.h"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

static SDL_Texture *pomo_back_button_image;

void ouvrir_POMME(SDL_AudioStream *stream1, const Uint8 *wav_data1, Uint32 wav_len1)
{
    pop_up = SDL_CreateWindow("Pommodoro :", 480, 900, SDL_WINDOW_BORDERLESS | SDL_WINDOW_ALWAYS_ON_TOP);
    renderPopup = SDL_CreateRenderer(pop_up, NULL);
    if (pop_up && renderPopup)
    {
        SDL_StartTextInput(pop_up);
        fond_window_pomodoro = IMG_LoadTexture(renderPopup, "images/pomodoro_fond.png");
        tokens_pomodoro_Image = IMG_LoadTexture(renderPopup, "images/tokens.png");
        pomo_back_button_image = IMG_LoadTexture(renderPopup, "images/Go_back.png");
        play_sound(stream1, wav_data1, wav_len1);
        pomme_ouvert = 1;
    }
}

void dessin_POMME()
{
    SDL_SetRenderDrawColor(renderPopup, 255, 255, 255, 255);
    SDL_RenderClear(renderPopup);
    SDL_RenderPresent(renderPopup);
}



/*travail meriem : */


/* ======================================================================
 * Remise à zéro (appelée une fois dans main)
 * ====================================================================== */
void pomodoro_init(void)
{
    pomo_etat = POMO_REGLAGE;
    pomo_saisie[0][0] = '\0';
    pomo_saisie[1][0] = '\0';
    pomo_len[0] = 0;
    pomo_len[1] = 0;
    pomo_champ = 0;
    pomo_duree_totale = 0;
    pomo_reste = 0.0f;
}


/* ======================================================================
 * Lit les deux champs, calcule la durée en secondes et lance le chrono
 * ====================================================================== */
void pomodoro_demarrer(void)
{
    int heures  = SDL_atoi(pomo_saisie[0]);      /* texte -> nombre ("" donne 0) */
    int minutes = SDL_atoi(pomo_saisie[1]);
    int total   = heures * 3600 + minutes * 60;

    if (total > POMO_MAX_HEURES * 3600)
    {
        total = POMO_MAX_HEURES * 3600;
    }
    if (total <= 0)
    {
        return;                                  /* rien à chronométrer */
    }

    /* on réécrit les champs : 90 minutes devient 1 h 30 */
    SDL_snprintf(pomo_saisie[0], sizeof(pomo_saisie[0]), "%d", total / 3600);
    SDL_snprintf(pomo_saisie[1], sizeof(pomo_saisie[1]), "%d", (total % 3600) / 60);
    pomo_len[0] = (int)SDL_strlen(pomo_saisie[0]);
    pomo_len[1] = (int)SDL_strlen(pomo_saisie[1]);

    pomo_duree_totale = total;
    pomo_reste = (float)total;
    pomo_etat = POMO_MARCHE;
}
/*travail camelia */
void close_POMME()
{
    if (!pomme_ouvert) return;
    SDL_StopTextInput(pop_up);
    SDL_DestroyTexture(fond_window_pomodoro);
    SDL_DestroyTexture(tokens_pomodoro_Image);
    SDL_DestroyTexture(pomo_back_button_image);
    SDL_DestroyRenderer(renderPopup);
    SDL_DestroyWindow(pop_up);
    fond_window_pomodoro = NULL;
    tokens_pomodoro_Image = NULL;
    pomo_back_button_image = NULL;
    renderPopup = NULL;
    pop_up = NULL;
    pomme_ouvert = 0;
}

/*travail meriem*/
/* ======================================================================
 * Événements de la fenêtre Pomodoro
 * ====================================================================== */
void pomodoro_evenement(SDL_Event event, Uint32 id_fenetre)
{
    /* chiffres tapés (seulement en mode réglage) */
    if (event.type == SDL_EVENT_TEXT_INPUT && event.text.windowID == id_fenetre && pomo_etat == POMO_REGLAGE)
    {
        int n = (int)SDL_strlen(event.text.text);
        for (int i = 0; i < n; i++)
        {
            char c = event.text.text[i];
            if (c >= '0' && c <= '9' && pomo_len[pomo_champ] < 2)
            {
                pomo_saisie[pomo_champ][pomo_len[pomo_champ]] = c;
                pomo_len[pomo_champ]++;
                pomo_saisie[pomo_champ][pomo_len[pomo_champ]] = '\0';

                /* heures complètes (2 chiffres) : on passe aux minutes */
                if (pomo_champ == 0 && pomo_len[0] == 2)
                {
                    pomo_champ = 1;
                }
            }
        }
    }

    /* touches spéciales (seulement en mode réglage) */
    if (event.type == SDL_EVENT_KEY_DOWN && event.key.windowID == id_fenetre && pomo_etat == POMO_REGLAGE)
    {
        if (event.key.key == SDLK_BACKSPACE)
        {
            if (pomo_len[pomo_champ] > 0)
            {
                pomo_len[pomo_champ]--;
                pomo_saisie[pomo_champ][pomo_len[pomo_champ]] = '\0';
            }
            else if (pomo_champ == 1)
            {
                pomo_champ = 0;                  /* minutes vides : retour aux heures */
            }
        }

        if (event.key.key == SDLK_TAB)
        {
            pomo_champ = 1 - pomo_champ;         /* 0 devient 1, 1 devient 0 */
        }

        if (event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER)
        {
            if (pomo_champ == 0)
            {
                pomo_champ = 1;
            }
            else
            {
                pomodoro_demarrer();
            }
        }
    }

    /* clics */
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT && event.button.windowID == id_fenetre)
    {
        SDL_FPoint souris = {event.button.x, event.button.y};

        /* clic sur un champ : il devient le champ actif */
        if (pomo_etat == POMO_REGLAGE)
        {
            if (SDL_PointInRectFloat(&souris, &pomo_zone_heures))
            {
                pomo_champ = 0;
            }
            if (SDL_PointInRectFloat(&souris, &pomo_zone_minutes))
            {
                pomo_champ = 1;
            }
        }

        /* bouton START / PAUSE / REPRISE */
        if (SDL_PointInRectFloat(&souris, &pomo_bouton_start))
        {
            if (pomo_etat == POMO_REGLAGE)
            {
                pomodoro_demarrer();
            }
            else if (pomo_etat == POMO_MARCHE)
            {
                pomo_etat = POMO_PAUSE;
            }
            else
            {
                pomo_etat = POMO_MARCHE;
            }
        }

        /* bouton RESET */
        if (SDL_PointInRectFloat(&souris, &pomo_bouton_reset))
        {
            if (pomo_etat == POMO_REGLAGE)
            {
                pomodoro_init();                 /* en réglage : on vide tout */
            }
            else
            {
                pomo_etat = POMO_REGLAGE;        /* chrono lancé : retour au réglage */
                pomo_reste = (float)pomo_duree_totale;   /* la durée choisie est conservée */
            }
        }
    }
}


/* ======================================================================
 * Fait avancer le chrono. Renvoie les tokens gagnés (0 si pas fini).
 * ====================================================================== */
int pomodoro_maj(float dt)
{
    if (pomo_etat != POMO_MARCHE)
    {
        return 0;
    }

    pomo_reste = pomo_reste - dt;
    if (pomo_reste > 0.0f)
    {
        return 0;
    }

    /* chrono terminé : 1 token par tranche de 5 minutes, au moins 1 */
    int gagnes = pomo_duree_totale / POMO_SECONDES_PAR_TOKEN;
    if (gagnes < 1)
    {
        gagnes = 1;
    }
    pomo_etat = POMO_REGLAGE;
    pomo_reste = (float)pomo_duree_totale;
    return gagnes;
}


/* ======================================================================
 * Dessin d'un champ (heures ou minutes). numero : 0 = heures, 1 = minutes
 * ====================================================================== */
void pomodoro_dessiner_champ(SDL_Renderer *render, SDL_FRect zone, int numero)
{
    char texte[8];
    int actif = 0;
    if (pomo_champ == numero)
    {
        actif = 1;
    }

    /* fond blanc + contur blue nuiy*/
    SDL_SetRenderDrawColor(render, 255, 252, 246, 255);
    SDL_RenderFillRect(render, &zone);
    SDL_SetRenderDrawColor(render, 38, 30, 78, 255);
    SDL_RenderRect(render, &zone);

    /* champ actif : deuxième cadre, un peu plus grand */
    if (actif == 1)
    {
        SDL_FRect cadre = {zone.x - 3.0f, zone.y - 3.0f, zone.w + 6.0f, zone.h + 6.0f};
        SDL_RenderRect(render, &cadre);
    }

    if (pomo_len[numero] == 0 && actif == 0)
    {
        /* champ vide et inactif : "00" en gris */
        SDL_SetRenderDrawColor(render, 170, 160, 185, 255);
        SDL_snprintf(texte, sizeof(texte), "00");
    }
    else
    {
        /* curseur clignotant : '_' pendant 500 ms, puis ' ' pendant 500 ms */
        char curseur[2] = " ";
        if (actif == 1 && pomo_len[numero] < 2 && (SDL_GetTicks() / 500) % 2 == 0)
        {
            curseur[0] = '_';
        }
        SDL_snprintf(texte, sizeof(texte), "%s%s", pomo_saisie[numero], curseur);
    }
    dessiner_texte(render, zone.x + 7.0f, zone.y + 9.0f, 4.0f, texte);
}
/* progression : 0.0 = vide, 1.0 = cercle complet */
void pomodoro_dessiner_cercle(SDL_Renderer *render, float progression)
{
    const float cx = 240.0f, cy = 350.0f;          /* centre du cercle du fond */
    const float r_int = 115.0f, r_ext = 126.0f;    /* bords de l'anneau */
    const float e = 900.0f / 680.0f; 
    int nb_traits = (int)(progression * 3000.0f);  /* 3000 traits = tour complet */

    SDL_SetRenderDrawColor(render, 230, 100, 130, 255);
    for (int i = 0; i < nb_traits; i++)
    {
        /* -PI/2 : on commence en haut */
        float angle = -SDL_PI_F / 2.0f + i * (2.0f * SDL_PI_F / 3000.0f);
        float c = SDL_cosf(angle);
        float s = SDL_sinf(angle);
        SDL_RenderLine(render, cx + r_int * c, (cy + r_int * s)*e,
                               cx + r_ext * c, (cy + r_ext * s)*e);
    }
}

/* ======================================================================
 * Dessin de toute la fenêtre Pomodoro 
 * ====================================================================== */
void pomodoro_dessiner(SDL_Renderer *render, SDL_Texture *fond)
{
    char texte[16];
    char texte_bouton[10];

    SDL_RenderTexture(render, fond, NULL, NULL);
    SDL_RenderTexture(render, pomo_back_button_image, NULL, &back_button);

    if (pomo_etat == POMO_REGLAGE)
    {
        /* les deux champs, le ":" entre eux et les petites étiquettes */
        pomodoro_dessiner_champ(render, pomo_zone_heures, 0);
        pomodoro_dessiner_champ(render, pomo_zone_minutes, 1);
        SDL_SetRenderDrawColor(render, 38, 30, 78, 255);
        dessiner_texte(render, 224.0f, 449.0f, 4.0f, ":");
        dessiner_texte(render, 171.0f, 500.0f, 2.0f, "h");
        dessiner_texte(render, 277.0f, 500.0f, 2.0f, "min");
    }
    else
    {
        /* temps restant : on découpe les secondes en heures, minutes, secondes */
        int sec = (int)SDL_ceilf(pomo_reste);
        int h = sec / 3600;
        int m = (sec % 3600) / 60;
        int s = sec % 60;
        float progression = (pomo_duree_totale - pomo_reste) / pomo_duree_totale;
        pomodoro_dessiner_cercle(render, progression);

        if (h > 0)
        {
            SDL_snprintf(texte, sizeof(texte), "%d:%02d:%02d", h, m, s);
        }
        else
        {
            SDL_snprintf(texte, sizeof(texte), "%02d:%02d", m, s);
        }

        SDL_SetRenderDrawColor(render, 38, 30, 78, 255);
        dessiner_texte(render, 240.0f - (float)SDL_strlen(texte) * 16.0f, 440.0f, 4.0f, texte);

        if (pomo_etat == POMO_PAUSE)
        {
            dessiner_texte(render, 176.0f, 385.0f, 2.0f, "EN PAUSE");
        }
    }

    /* les deux boutons */
    SDL_SetRenderDrawColor(render, 38, 30, 78, 255);
    SDL_RenderFillRect(render, &pomo_bouton_start);
    SDL_RenderFillRect(render, &pomo_bouton_reset);
    SDL_SetRenderDrawColor(render, 255, 255, 255, 255);

    if (pomo_etat == POMO_MARCHE)
    {
        SDL_snprintf(texte_bouton, sizeof(texte_bouton), "PAUSE");
    }
    else if (pomo_etat == POMO_PAUSE)
    {
        SDL_snprintf(texte_bouton, sizeof(texte_bouton), "REPRISE");
    }
    else
    {
        SDL_snprintf(texte_bouton, sizeof(texte_bouton), "START");
    }
    /* centrage : une lettre fait 8 x 3 = 24 px, donc la moitié du texte = longueur x 12 */
    dessiner_texte(render, 240.0f - (float)SDL_strlen(texte_bouton) * 12.0f, 740.0f, 3.0f, texte_bouton);
    dessiner_texte(render, 240.0f - 5.0f * 12.0f, 815.0f, 3.0f, "RESET");
}