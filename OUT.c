#include "variables.h"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

static const float SOL          = 475.0f;
static const float HAUTEUR_MAX  = 360.0f;
static const float vitesse_saut = 400.0f;
static int phase_saut = 0;
float timer_suspendu = 0.0f;


SDL_Texture *charger(SDL_Renderer *r, const char *fichier)
{
    SDL_Texture *t = IMG_LoadTexture(r, fichier);
    if (!t) printf("erreur chargement %s : %s\n", fichier, SDL_GetError());
    return t;
}

void ouvrir_OUT()
{
    
    pop_up = SDL_CreateWindow("OUTSIDE :", 480, 900, SDL_WINDOW_BORDERLESS);
    if (!pop_up) { printf("erreur window : %s\n", SDL_GetError()); return; }
    renderPopup = SDL_CreateRenderer(pop_up, NULL);
    if (!renderPopup) { printf("erreur renderer : %s\n", SDL_GetError()); SDL_DestroyWindow(pop_up); pop_up = NULL; return; }
    Fond_out_BG2__Image = IMG_LoadTexture(renderPopup, "out_fond2.png");
    Fond_out_BG1__Image = IMG_LoadTexture(renderPopup, "out_fond.png");
    Quitter_out_Image = IMG_LoadTexture(renderPopup, "quitter_out.png");
    progression_rose_OUT_fix_Image = IMG_LoadTexture(renderPopup, "progression_barre_rose.png");
    progression_rose_OUT_Image = IMG_LoadTexture(renderPopup, "progression_barre_rose.png");
    progression_rose_carre_OUT_Image = IMG_LoadTexture(renderPopup, "progression_carre_rose.png");
    Barre_de_dvp_vide_bleu_OUT_Image = IMG_LoadTexture(renderPopup, "Brre_de_pregres_vide.png");
    Fond_OUT_image = IMG_LoadTexture(renderPopup, "outside.png");
    Fond_OUT_DUPP_image = IMG_LoadTexture(renderPopup, "outside.png");
    charger_bunny();
    Forground_out_image = IMG_LoadTexture(renderPopup, "outside_forground.png");
    Forground_out_DUPP_image = IMG_LoadTexture(renderPopup, "outside_forground.png");
    button_jump_image[0] = IMG_LoadTexture(renderPopup, "jump_button_unclicked.png");
    button_jump_image[1] = IMG_LoadTexture(renderPopup, "jump_button_clicked.png");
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

void dessin_out(float dt)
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
    if((phase_saut==1)||(phase_saut==2)||(phase_saut==3))
    {
        SDL_RenderTexture(renderPopup, button_jump_image[1], NULL, &button_jump);
    }
    else
    {
        SDL_RenderTexture(renderPopup, button_jump_image[0], NULL, &button_jump);
    }
    animer_bunny(dt);
    SDL_RenderTexture(renderPopup, Forground_out_image, NULL, &Forground_out);
    SDL_RenderTexture(renderPopup, Forground_out_DUPP_image, NULL, &Forground_out_DUPP);
    SDL_RenderPresent(renderPopup);
        
        
    if (Fond_out.x >= -1099)
        {
            Fond_out.x -= vitesse * dt;
            Forground_out.x -= vitesse * dt;
        }
    else if (Fond_out.x < -1099)
        {
            Fond_out.x = 0;
            Forground_out.x = 0;
        }
    if (Fond_DUPP_out.x >= 0)
    {
        Fond_DUPP_out.x -= vitesse * dt;
        Forground_out_DUPP.x -= vitesse * dt;
    }
    else if (Fond_DUPP_out.x < 0)
    {
        Fond_DUPP_out.x = 1099;
        Forground_out_DUPP.x = 1099;
    }
    
}

void close_out(void)
{
    SDL_Texture **textures[] = {
        &Fond_OUT_image, &Fond_OUT_DUPP_image, &Forground_out_image, &Forground_out_DUPP_image,
        &Quitter_out_Image, &progression_rose_carre_OUT_Image, &progression_rose_OUT_Image,
        &progression_rose_OUT_fix_Image, &Barre_de_dvp_vide_bleu_OUT_Image,
        &Fond_out_BG1__Image, &Fond_out_BG2__Image,
        &button_jump_image[0], &button_jump_image[1]
    };
    for (int i = 0; i < (int)(sizeof(textures) / sizeof(textures[0])); i++)
    {
        SDL_DestroyTexture(*textures[i]);
        *textures[i] = NULL;
    }
    for (int i = 0; i < 6; i++)          
    {
        SDL_DestroyTexture(bunny_walk_image[i]);
        bunny_walk_image[i] = NULL;
    }
    SDL_DestroyRenderer(renderPopup);
    SDL_DestroyWindow(pop_up);
    pop_up = NULL;
    renderPopup = NULL;

    Fond_out.x = 0.0f;  Fond_DUPP_out.x = 1099.0f;
    Forground_out.x = 0.0f;  Forground_out_DUPP.x = 1099.0f;
    bunny_frame = 1;  bunny_timmer = 0.0f;
    timer_suspendu = 0.0f;  phase_saut = 0;
    bunny_walk.y = SOL;
    out_ouvert = 0;
}

void confirmer_arret_open(void)
{
    if(pop_up_out) return;
    pop_up_out = SDL_CreateWindow("", 480, 900, SDL_WINDOW_BORDERLESS);
    render_pop_up_out = SDL_CreateRenderer(pop_up_out, NULL);
    Message_arret_promenade_image = IMG_LoadTexture(render_pop_up_out, "verification_quiter.png");
    quitter_NON_image = IMG_LoadTexture(render_pop_up_out, "quitter_NO.png");
    quitter_YES_image = IMG_LoadTexture(render_pop_up_out, "quitter_YES.png");
    SDL_RenderTexture(render_pop_up_out, Message_arret_promenade_image, NULL, &Message_arret_promenade);
    SDL_RenderTexture(render_pop_up_out, quitter_NON_image, NULL, &quitter_NON);
    SDL_RenderTexture(render_pop_up_out, quitter_YES_image, NULL, &quitter_YES);
    SDL_RenderPresent(render_pop_up_out);
    arreter_out = 1;
}
void confirmer_arret_close(void)
{
    SDL_DestroyTexture(quitter_YES_image);
    SDL_DestroyTexture(quitter_NON_image);
    SDL_DestroyTexture(Message_arret_promenade_image);
    SDL_DestroyRenderer(render_pop_up_out);
    SDL_DestroyWindow(pop_up_out);
    quitter_YES_image = NULL;
    quitter_NON_image = NULL;
    Message_arret_promenade_image = NULL;
    pop_up_out = NULL;
    render_pop_up_out = NULL;
    arreter_out = 0;
}

void charger_bunny(void)
{
    char nom[20];
    for (int i = 1; i <= 5; i++)
    {
        snprintf(nom, 20, "bunny_run_%d.png", i);
        bunny_walk_image[i] = IMG_LoadTexture(renderPopup, nom);
        if (!bunny_walk_image[i])
        {
            printf("erreur %s : %s\n", nom, SDL_GetError());
        }
    }
    bunny_walk_image[0]=IMG_LoadTexture(renderPopup, "Bunny_Jump.png");
}

void animer_bunny(float dt)
{
    bunny_timmer += dt;
    if (bunny_timmer >= 0.1)
    {
        bunny_timmer -= 0.1;
        if (bunny_frame == 5)
        {
            bunny_frame = 1;
        }
        else
        {
            bunny_frame = bunny_frame + 1;
        }
    }

       if (phase_saut == 1)                         
    {
        bunny_walk.y -= vitesse_saut * dt;
        if (bunny_walk.y <= HAUTEUR_MAX)
        {
            bunny_walk.y = HAUTEUR_MAX;
            timer_suspendu = 0.0f;
            phase_saut = 3;                    
        }
    }
    else if (phase_saut == 3)                   
    {
        timer_suspendu += dt;
        if (timer_suspendu >= DUREE_SUSPENDU)
            phase_saut = 2;                     
    }
    else if (phase_saut == 2)                    
    {
        bunny_walk.y += vitesse_saut * dt;
        if (bunny_walk.y >= SOL)
        {
            bunny_walk.y = SOL;
            phase_saut = 0;
        }
    }
    SDL_Texture *image = bunny_walk_image[bunny_frame];
    if (phase_saut != 0)
        image = bunny_walk_image[0];

    if (!SDL_RenderTexture(renderPopup, image, NULL, &bunny_walk))
        printf("bunny frame %d : %s\n", bunny_frame, SDL_GetError());
}

void bunny_demander_saut(void)
{
    if (phase_saut == 0)                    
        phase_saut = 1;
}
