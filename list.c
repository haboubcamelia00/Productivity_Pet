#include "variables.h"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

/*variables meriem : */
/* ======================================================================
 * Variables de la to-do liste
 * ====================================================================== */
static Tache taches[MAX_TACHES];
static int   nb_taches = 0;
static char  saisie[LONGUEUR_TACHE] = "";   /* texte en cours de frappe */
static int   saisie_len = 0;                /* longueur en octets du texte */
static float scroll_list = 0.0f;            /* décalage de la molette */
static int   ajouter_tache = 0;             /* passe à 1 si Entrée ou bouton "Ajouter" */
/* Zones cliquables / dessinées de la fenêtre TO-DO */
static const SDL_FRect zone_saisie    = {20.0f, 70.0f, 340.0f, 40.0f},
                       bouton_ajouter = {370.0f, 70.0f, 90.0f, 40.0f},
                       zone_liste     = {LISTE_X, LISTE_Y, LISTE_W, LISTE_H},
                       bulle          = {230.0f, 520.0f, 230.0f, 100.0f};


/*camelia */
void ouvrir_list(SDL_AudioStream *stream1, const Uint8 *wav_data1, Uint32 wav_len1)
{
    pop_up = SDL_CreateWindow("TO-DO :", 480, 400, 0);
    renderPopup = SDL_CreateRenderer(pop_up, NULL);
    if (pop_up && renderPopup)
    {
        SDL_StartTextInput(pop_up);
        lapin_Image = IMG_LoadTexture(renderPopup, "images/rabbit.png");
        tokens_list_Image = IMG_LoadTexture(renderPopup, "images/cpt_tokens_Image.png");
        play_sound(stream1, wav_data1, wav_len1);
        List_ouvert = 1;
    }
}



void dessin_list()
{
    
}

/*Travail meriem : */

/* ======================================================================
 * Une tâche = un texte + "fait" + "payé" (pour ne pas gagner des tokens
 * en cochant/décochant en boucle).
 * ====================================================================== */

void todo_init(void)
{
    nb_taches = 0;
    saisie[0] = '\0';
    saisie_len = 0;
    scroll_list = 0.0f;
    ajouter_tache = 0;
}

void close_list()
{
     if (!List_ouvert) return;
    SDL_StopTextInput(pop_up);
    SDL_DestroyTexture(lapin_Image);
    SDL_DestroyTexture(tokens_list_Image);
    SDL_DestroyRenderer(renderPopup);
    SDL_DestroyWindow(pop_up);
    lapin_Image = NULL;
    tokens_list_Image = NULL;
    renderPopup = NULL;
    pop_up = NULL;
    List_ouvert = 0;
}

int todo_evenement(SDL_Event event, Uint32 id_fenetre)
{
    int gagnes = 0;

    /* texte tapé (SDL_EVENT_TEXT_INPUT gère les accents/majuscules) */
    if (event.type == SDL_EVENT_TEXT_INPUT && event.text.windowID == id_fenetre)
    {
        int n = (int)SDL_strlen(event.text.text);
        if (saisie_len + n < LONGUEUR_TACHE)          /* il reste de la place */
        {
            SDL_strlcat(saisie, event.text.text, sizeof(saisie));
            saisie_len = (int)SDL_strlen(saisie);
        }
    }

    /*  touches spéciales (effacer / valider) */
    if (event.type == SDL_EVENT_KEY_DOWN && event.key.windowID == id_fenetre)
    {
        if (event.key.key == SDLK_BACKSPACE && saisie_len > 0)
        {
            /* on recule d'un octet, puis tant que c'est un octet de
             * continuation UTF-8 (10xxxxxx) on recule encore : on efface
             * ainsi un caractère entier, même avec un accent */
            saisie_len--;
            saisie[saisie_len] = '\0';
        }
        if (event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER)
        {
            ajouter_tache = 1;                         /* traité après la boucle d'événements */
        }
    }

    /* molette pour faire défiler la liste */
    if (event.type == SDL_EVENT_MOUSE_WHEEL && event.wheel.windowID == id_fenetre)
    {
        scroll_list += event.wheel.y * 30.0f;
    }

    /*  clics dans la fenêtre TO-DO */
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT && event.button.windowID == id_fenetre)
    {
        SDL_FPoint souris = {event.button.x, event.button.y};

        /* clic sur le bouton "Ajouter" */
        if (SDL_PointInRectFloat(&souris, &bouton_ajouter))
        {
            ajouter_tache = 1;
        }

        /* clic dans la liste : case à cocher ou croix */
        if (SDL_PointInRectFloat(&souris, &zone_liste))
        {
            int a_supprimer = -1;
            for (int i = 0; i < nb_taches; i++)
            {
                float y = LISTE_Y + i * LIGNE_H + scroll_list;
                SDL_FRect case_r = {LISTE_X + 10.0f, y + 6.0f, 28.0f, 28.0f};
                SDL_FRect croix  = {LISTE_X + LISTE_W - 40.0f, y + 6.0f, 28.0f, 28.0f};
                if (SDL_PointInRectFloat(&souris, &case_r))
                {
                    taches[i].fait = !taches[i].fait;              /* coche / décoche */
                    if (taches[i].fait && !taches[i].paye)
                    {
                        taches[i].paye = 1;                        /* récompense une seule fois */
                        gagnes += RECOMPENSE;
                    }
                }
                else if (SDL_PointInRectFloat(&souris, &croix))
                {
                    a_supprimer = i;
                }
            }
            if (a_supprimer >= 0)                                  /* décaler les tâches suivantes */
            {
                for (int i = a_supprimer; i < nb_taches - 1; i++)
                {
                    taches[i] = taches[i + 1];
                }
                nb_taches--;
            }
        }
    }

    return gagnes;
}

void todo_maj(void)
{
    if (ajouter_tache && saisie_len > 0 && nb_taches < MAX_TACHES)
    {
        SDL_strlcpy(taches[nb_taches].texte, saisie, LONGUEUR_TACHE);
        taches[nb_taches].fait = 0;
        taches[nb_taches].paye = 0;
        nb_taches++;
        saisie[0] = '\0';
        saisie_len = 0;
    }
    ajouter_tache = 0;
}

void todo_dessiner(SDL_Renderer *render, int tokens, SDL_Texture *lapin, SDL_Texture *icone_tokens)
{
    char texte[64];

    /* limites du défilement : jamais plus haut que le début, ni plus bas que la fin */
    float max_scroll = (float)(nb_taches * LIGNE_H - LISTE_H);
    if (max_scroll < 0.0f) max_scroll = 0.0f;
    if (scroll_list > 0.0f) scroll_list = 0.0f;
    if (scroll_list < -max_scroll) scroll_list = -max_scroll;

    /* nombre de tâches faites (pour la bulle) */
    int nb_faites = 0;
    for (int i = 0; i < nb_taches; i++) if (taches[i].fait) nb_faites++;

    /* fond beige */
    SDL_SetRenderDrawColor(render, 235, 222, 212, 255);
    SDL_RenderClear(render);

    /* titre + tokens en haut */
    SDL_SetRenderDrawColor(render, 74, 59, 46, 255);
    dessiner_texte(render, 20.0f, 25.0f, 2.0f, "TO-DO LIST");
    SDL_SetRenderDrawColor(render, 217, 154, 30, 255);
    SDL_snprintf(texte, sizeof(texte), ": %d", tokens);
    dessiner_texte(render, 460.0f - (float)SDL_strlen(texte) * 16.0f, 25.0f, 2.0f, texte);

    /* zone de saisie */
    SDL_SetRenderDrawColor(render, 255, 250, 245, 255);
    SDL_RenderFillRect(render, &zone_saisie);
    SDL_SetRenderDrawColor(render, 74, 59, 46, 255);
    SDL_RenderRect(render, &zone_saisie);
    if (saisie_len == 0)
    {
        SDL_SetRenderDrawColor(render, 150, 140, 130, 255);
        dessiner_texte(render, 30.0f, 82.0f, 2.0f, "Nouvelle tache...");
    }
    else
    {
        char affichage[LONGUEUR_TACHE + 2];
        /* curseur clignotant : '_' pendant 500 ms, puis ' ' pendant 500 ms */
        SDL_snprintf(affichage, sizeof(affichage), "%s%s", saisie, ((SDL_GetTicks() / 500) % 2 == 0) ? "_" : " ");
        dessiner_texte(render, 30.0f, 82.0f, 2.0f, affichage);
    }

    /* bouton Ajouter */
    SDL_SetRenderDrawColor(render, 76, 175, 112, 255);
    SDL_RenderFillRect(render, &bouton_ajouter);
    SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
    dessiner_texte(render, bouton_ajouter.x + 3.0f, bouton_ajouter.y + 14.0f, 1.5f, "Ajouter");

    /* liste des tâches  */
    for (int i = 0; i < nb_taches; i++)
    {
        float y = LISTE_Y + i * LIGNE_H + scroll_list;
        SDL_FRect ligne  = {LISTE_X, y, LISTE_W, 40.0f};
        SDL_FRect case_r = {LISTE_X + 10.0f, y + 6.0f, 28.0f, 28.0f};
        SDL_FRect croix  = {LISTE_X + LISTE_W - 40.0f, y + 6.0f, 28.0f, 28.0f};
        SDL_SetRenderDrawColor(render, 255, 250, 245, 255);
        SDL_RenderFillRect(render, &ligne);

        /* case : cochée = remplie en vert avec un "v" blanc, sinon contour marron */
        if (taches[i].fait)
        {
            SDL_SetRenderDrawColor(render, 76, 175, 112, 255);
            SDL_RenderFillRect(render, &case_r);
            SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
            SDL_RenderLine(render, case_r.x + 6, case_r.y + 15, case_r.x + 12, case_r.y + 21);
            SDL_RenderLine(render, case_r.x + 12, case_r.y + 21, case_r.x + 22, case_r.y + 7);
        }
        else
        {
            SDL_SetRenderDrawColor(render, 74, 59, 46, 255);
            SDL_RenderRect(render, &case_r);
        }

        /* texte (gris + barré si fait) */
        float tx = LISTE_X + 52.0f;
        if (taches[i].fait) SDL_SetRenderDrawColor(render,  150, 140, 130, 255);
        else                SDL_SetRenderDrawColor(render, 0, 0, 0, 255);
        dessiner_texte(render, tx, y + 10.0f, 2.0f, taches[i].texte);
        if (taches[i].fait)
        {
            float largeur = (float)SDL_strlen(taches[i].texte) * 16.0f;   /* 8 px x échelle 2 */
            SDL_RenderLine(render, tx, y + 20.0f, tx + largeur, y + 20.0f);
        }

        /* croix de suppression */
        SDL_SetRenderDrawColor(render, 229, 81, 63, 255);
        dessiner_texte(render, croix.x + 6.0f, y + 12.0f, 2.0f, "x");
    }
    if (nb_taches == 0)
    {
        SDL_SetRenderDrawColor(render, 150, 140, 130, 255);
        dessiner_texte(render, LISTE_X + 10.0f, LISTE_Y + 15.0f, 2.0f, "Aucune tache.");
    }

    /* lapin dessiné avec la texture de la fenêtre TO-DO (200 px de haut) */
    if (lapin)
    {
        float lw, lh;
        SDL_GetTextureSize(lapin, &lw, &lh);
        SDL_FRect lapin_r = {20.0f, 470.0f, lw * 200.0f / lh, 200.0f};
        SDL_RenderTexture(render, lapin, NULL, &lapin_r);
    }

    /* icône tokens (texture de la fenêtre TO-DO) */
    if (icone_tokens)
    {
        float tw, th;
        SDL_GetTextureSize(icone_tokens, &tw, &th);
        SDL_FRect tokens_r = {380.0f, 19.0f, tw * 30.0f / th, 30.0f};
        SDL_RenderTexture(render, icone_tokens, NULL, &tokens_r);
    }

    /* bulle : progression + encouragement */
    SDL_SetRenderDrawColor(render, 255, 250, 245, 255);
    SDL_RenderFillRect(render, &bulle);
    SDL_SetRenderDrawColor(render, 245, 181, 192, 255);
    SDL_RenderRect(render, &bulle);
    SDL_SetRenderDrawColor(render, 74, 59, 46, 255);
    SDL_snprintf(texte, sizeof(texte), "%d/%d taches", nb_faites, nb_taches);
    dessiner_texte(render, bulle.x + 15.0f, bulle.y + 20.0f, 2.0f, texte);
    SDL_SetRenderDrawColor(render, 150, 140, 130, 255);
    if (nb_taches == 0)               dessiner_texte(render, bulle.x + 15.0f, bulle.y + 62.0f, 1.5f, "Ajoute une tache");
    else if (nb_faites == nb_taches)  dessiner_texte(render, bulle.x + 15.0f, bulle.y + 62.0f, 1.5f, "Tout est fait !");
    else                              dessiner_texte(render, bulle.x + 15.0f, bulle.y + 62.0f, 1.5f, "Courage !");
}