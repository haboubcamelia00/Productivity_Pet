#include "variables.h"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

static const float SOL          = 475.0f;
static const float HAUTEUR_MAX  = 360.0f;
static const float vitesse_saut = 400.0f;
static int phase_saut = 0;
float timer_suspendu = 0.0f;
static int pause = 0.0f;
/*meriem*/
static int tokens = 0, nourriture = 0;
/*fin meriem*/


SDL_Texture *charger(SDL_Renderer *r, const char *fichier)
{
    SDL_Texture *t = IMG_LoadTexture(r, fichier);
    if (!t) printf("erreur chargement %s : %s\n", fichier, SDL_GetError());
    return t;
}

void ouvrir_OUT()
{
    
    pop_up = SDL_CreateWindow("OUTSIDE :", 480, 900, SDL_WINDOW_BORDERLESS | SDL_WINDOW_ALWAYS_ON_TOP);
    if (!pop_up) { printf("erreur window : %s\n", SDL_GetError()); return; }
    renderPopup = SDL_CreateRenderer(pop_up, NULL);
    if (!renderPopup) { printf("erreur renderer : %s\n", SDL_GetError()); SDL_DestroyWindow(pop_up); pop_up = NULL; return; }

    SDL_SetRenderVSync(renderPopup, 1);
    Fond_out_BG2__Image = IMG_LoadTexture(renderPopup, "images/out_fond2.png");
    Fond_out_BG1__Image = IMG_LoadTexture(renderPopup, "images/out_fond.png");
    Quitter_out_Image = IMG_LoadTexture(renderPopup, "images/quitter_out.png");
    progression_rose_OUT_fix_Image = IMG_LoadTexture(renderPopup, "images/progression_barre_rose.png");
    progression_rose_OUT_Image = IMG_LoadTexture(renderPopup, "images/progression_barre_rose.png");
    progression_rose_carre_OUT_Image = IMG_LoadTexture(renderPopup, "images/progression_carre_rose.png");
    Barre_de_dvp_vide_bleu_OUT_Image = IMG_LoadTexture(renderPopup, "images/Brre_de_pregres_vide.png");
    Fond_OUT_image = IMG_LoadTexture(renderPopup, "images/outside.png");
    Fond_OUT_DUPP_image = IMG_LoadTexture(renderPopup, "images/outside.png");
    charger_bunny();
    Forground_out_image = IMG_LoadTexture(renderPopup, "images/outside_forground.png");
    Forground_out_DUPP_image = IMG_LoadTexture(renderPopup, "images/outside_forground.png");
    button_jump_image[0] = IMG_LoadTexture(renderPopup, "images/jump_button_unclicked.png");
    button_jump_image[1] = IMG_LoadTexture(renderPopup, "images/jump_button_clicked.png");
    token_to_collect = IMG_LoadTexture(renderPopup, "images/tokens.png");
    food_to_collect = IMG_LoadTexture(renderPopup, "images/food.png");
    difficulte_image[0] = IMG_LoadTexture(renderPopup, "images/button_Easy.png");
    difficulte_image[1] = IMG_LoadTexture(renderPopup, "images/button_Medium.png");
    difficulte_image[2] = IMG_LoadTexture(renderPopup, "images/button_Hard.png");
    difficulte_image[3] = IMG_LoadTexture(renderPopup, "images/button_Easy_clicked.png");
    difficulte_image[4] = IMG_LoadTexture(renderPopup, "images/button_Medium_clicked.png");
    difficulte_image[5] = IMG_LoadTexture(renderPopup, "images/button_Hard_clicked.png");
    Got_reward_out_image = IMG_LoadTexture(renderPopup, "images/carotte_caught.png");
    back_button_image = IMG_LoadTexture(renderPopup, "images/Go_back.png");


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

    SDL_RenderTexture(renderPopup, food_to_collect, NULL, &to_collect_out);
    SDL_RenderTexture(renderPopup, Forground_out_image, NULL, &Forground_out);
    SDL_RenderTexture(renderPopup, Forground_out_DUPP_image, NULL, &Forground_out_DUPP);
    SDL_RenderTexture(renderPopup, difficulte_image[0], NULL, &easy);
    SDL_RenderTexture(renderPopup, difficulte_image[1], NULL, &medium);
    SDL_RenderTexture(renderPopup, difficulte_image[2], NULL, &high);
    if (difficulte == 1)
    {
        SDL_RenderTexture(renderPopup, difficulte_image[3], NULL, &easy);
    }
    else if (difficulte == 2)
    {
        SDL_RenderTexture(renderPopup, difficulte_image[4], NULL, &medium);
    }
    else if (difficulte == 3)
    {
        SDL_RenderTexture(renderPopup, difficulte_image[5], NULL, &high);
    }
    SDL_RenderTexture(renderPopup, back_button_image, NULL, &back_button);
    
    TIMER_OUT();
    
        
        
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
    
    if(SDL_HasRectIntersectionFloat(&bunny_walk, &to_collect_out))
    {
        to_collect_out.x = -to_collect_out.w;
        pause = 55.0f;
    }
    if ((pause>0))
    {
        SDL_RenderTexture(renderPopup, Got_reward_out_image, NULL, &Got_reward_out);
        pause = pause - dt;
    }
    SDL_RenderPresent(renderPopup);

    /* Partie jouable de OUT en trois niveau de difficulté : */

    if(difficulte == 1)
    {
        difficulte1(dt);
    }

    else if (difficulte == 2)
    {
        /*piege :
        Phase 1 : le token est dans la premiere moitie de lecran.
         -- si le lapin saute
         ----- alors : le token descend
         -- sinon
         ----- alors : le token reste en haut
         Phase 2 : le token est a une distance ou le lapin peut lavoir en sautant
         -- le token monte pour devenir non atteignable
         Phase 3  : le token est derriere le lapin
         -- le token revient a postion d'origine
         */
        difficulte2(dt);
    }

    
    else if (difficulte == 3)
    {
        /* Piège :  
        Si le token commence le cycle a y == 400.0f (haut = 1) :
        -- mm pincipe que difficulté 2

        Si le token commence le cycle a y == 540.0f (haut = 0) :
        --Phase 1 : le token est dans la premiere moitie de lecran.
        ---- si le lapin saute
        ------- alors : le token monte
        ---- sinon
        ------- alors : le token reste en bas
        --Phase 2 : le token est a une distance ou le lapin peut lavoir
        ---- le token monte
        -------- si le lapin saute
        ------------- alors : le token monte pour devenir non atteignable
        --Phase 3  : le token est derriere le lapin
        ---- le token revient a postion d'origine
        */
        difficulte3(dt);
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
    Message_arret_promenade_image = IMG_LoadTexture(render_pop_up_out, "images/verification_quiter.png");
    quitter_NON_image = IMG_LoadTexture(render_pop_up_out, "images/quitter_NO.png");
    quitter_YES_image = IMG_LoadTexture(render_pop_up_out, "images/quitter_YES.png");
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
    char nom[32];
    for (int i = 1; i <= 5; i++)
    {
        snprintf(nom, sizeof nom, "images/bunny_run_%d.png", i);
        bunny_walk_image[i] = IMG_LoadTexture(renderPopup, nom);
        if (!bunny_walk_image[i])
        {
            printf("erreur %s : %s\n", nom, SDL_GetError());
        }
    }
    bunny_walk_image[0]=IMG_LoadTexture(renderPopup, "images/Bunny_Jump.png");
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

void difficulte1(float dt)
{
    to_collect_out.y = 400.0f;
    if ((to_collect_out.x <= 900) && (to_collect_out.x > - 900))
    {
        to_collect_out.x -= vitesse_collect * dt;
    }
    else 
    {
        to_collect_out.x = 900;
    }
}

void difficulte2(float dt)
{
    /*mvt token*/
        if ((to_collect_out.x <= 750) && (to_collect_out.x > - 750))
        {
            to_collect_out.x -= vitesse_collect * dt;
        }
        else 
        {
            to_collect_out.x = 750;
        }

        

        /*Si il y a pas de saut hors la zone de phase 1, le token et en haut */
        if ((phase_saut == 0) && !((to_collect_out.x <= 480 ) && (to_collect_out.x > 290)))
        {
            to_collect_out.y = 400.0f;
        }
        /*Dans la phase 1 : */
        if ((to_collect_out.x <= 480 ) && (to_collect_out.x > 290) )
        {
            if((phase_saut!=0))
            {
                to_collect_out.y = 540.0f;
            }
            else if (bunny_walk.y == 475.0f)
            {
                to_collect_out.y = 400.0f;
            }
         }
         /*Dans la phase 2 : */
         else if ((to_collect_out.x <= 290) && (to_collect_out.x >= 190 - to_collect_out.w ))
         {
            if((phase_saut!=0))
            {
                to_collect_out.y = 320.0f;
            }
            else
            {
                to_collect_out.y = 400.0f;
            }
         }
         /*Dans la phase 3 : */
         else if (to_collect_out.x < 190 - to_collect_out.w)
         {
            to_collect_out.y = 400.0f;
         }
}

void difficulte3(float dt)
{
    /* mvt token : */
        if ((to_collect_out.x <= 750) && (to_collect_out.x > - 750))
        {
            to_collect_out.x -= vitesse_collect * dt;
        }
        else 
        {
            to_collect_out.x = 750;
            /*initialise la hauteur du token randomly a 400.0f ou a 540.0f a chaque fin de cycle*/
            haut = (SDL_rand(2) == 0);
            to_collect_out.y = haut ? 400.0f : 540.0f;

            /*principe de SDL_rand(2) : elle renvoie 0 ou 1 de facon aleatoire et 
            la partie ? _ : _ associe la variable a lun des deux chiffres saisis*/
        }

        
       if(haut == 1)
       {
            /* on garde le mm piege qu'avant */
                    /*Si il y a pas de saut hors la zone de phase 1, le token et en haut */
            if ((phase_saut == 0) && !((to_collect_out.x <= 480 ) && (to_collect_out.x > 290)))
            {
                to_collect_out.y = 400.0f;
            }
            /*Dans la phase 1 : */
            if ((to_collect_out.x <= 480 ) && (to_collect_out.x > 290) )
            {
                if((phase_saut==1) || (phase_saut==2))
                {
                    to_collect_out.y = 540.0f;
                }
            }
            /*Dans la phase 2 : */
            else if ((to_collect_out.x <= 290) && (to_collect_out.x >= 190 - to_collect_out.w ))
            {
                if((phase_saut==1) || (phase_saut==3))
                {
                    to_collect_out.y = 320.0f;
                }
            }
            /*Dans la phase 3 : */
            else if (to_collect_out.x < bunny_walk.x - to_collect_out.w)
            {
                to_collect_out.y = 400.0f;
            }
        }
        else if(haut == 0)
        {
            /*Dans la phase 1 : */
            if ((to_collect_out.x <= 480 ) && (to_collect_out.x > 290) )
            {
                if((phase_saut==1))
                {
                    to_collect_out.y = 400.0f;
                }
            }
            /*Dans la phase 2 : */
            else if ((to_collect_out.x <= 290) && (to_collect_out.x >= 185 - to_collect_out.w ))
            {
                if(phase_saut==1)
                {
                    to_collect_out.y = 320.0f;
                }
                else if (phase_saut == 0)
                {
                    to_collect_out.y = 400.0f;
                }
            }
            /*Dans la phase 3 : */
            else if (to_collect_out.x < 185 - to_collect_out.w)
            {
                to_collect_out.y = 540.0f;
            }
        }
}

void cooldown(float dt)
{
    
        if ( T >= 0)
        {
            T = T - dt;
            if (T < 0)
            {
                cool = 1;
            }
        }
}
