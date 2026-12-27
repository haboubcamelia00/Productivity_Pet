#ifndef ACCEUIL_H
#define ACCEUIL_H

#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#define vitesse 150.0f
#define vitesse_collect 120.0f
#define vitesse_progression_OUT 0.226f
#define DUREE_SUSPENDU 0.18f
#define Temps_cooldown 3600.0f /* en (s), donc 1h */



extern int finni, arreter_out, run, pomme_ouvert,
       List_ouvert, shop_ouvert, out_ouvert,
       clothe_ouvert, promenade, bunny_frame, collected,
       difficulte, haut, cool, caught;
extern int popup_cooldown;
extern float bunny_timmer, T;
extern float timer_suspendu;

extern SDL_Window *pop_up_out;
extern SDL_Renderer *render_pop_up_out;

extern SDL_FRect Fond_Acceuil, icone_shop, icone_pomodoro, icone_list,
                 icone_sleep, icone_eat, icone_clothe, icone_out;

extern SDL_Window *pop_up;
extern SDL_Renderer *renderPopup;
extern SDL_Event event;

extern TTF_Font *timmer_cooldown;

/*fonctions : */
void progression_barre(const float, int *, float);
void promenade_finnie(SDL_FRect, int);
void fermer_promenade_finnie(void);
void fermer_cooldown_non_finni(void);
void cooldown_non_finni(void);
void demarer_cooldown(void);
void dessin_cooldown_popup(void);
void dessiner_texte(SDL_Renderer *r, float x, float y, float echelle, const char *t);
void TIMER_OUT(void);

SDL_Texture *charger(SDL_Renderer *r, const char *fichier);

/* out : */
extern SDL_Texture *cooldown_non_finni_image, *Forground_out_image, *Forground_out_DUPP_image, *Fond_OUT_image, *Fond_OUT_DUPP_image, *progression_rose_carre_OUT_Image,
                   *progression_rose_OUT_fix_Image, *progression_rose_OUT_Image,
                   *Barre_de_dvp_vide_bleu_OUT_Image, *Quitter_out_Image,
                   *Fond_out_BG1__Image, *Fond_out_BG2__Image,
                   *Message_arret_promenade_image, *quitter_YES_image,
                   *quitter_NON_image, *finni_image, *bunny_walk_image[6],
                   *button_jump_image[2], *token_to_collect, *food_to_collect,
                   *difficulte_image[6], *back_button_image, *Got_reward_out_image;

extern SDL_FRect progression_rose_rose_OUT, progression_rose_OUT_fix, progression_rose_OUT,
                 Barre_de_dvp_vide_bleu_OUT, Quitter_out, Fond_out_BG1, Fond_out_BG2,
                 Fond_out, Forground_out, Forground_out_DUPP, Fond_DUPP_out, Message_arret_promenade,
                 quitter_NON, quitter_YES, finni_rec, bunny_walk, button_jump, to_collect_out,
                 easy, medium, high, back_button, Got_reward_out;

/*fonctions : */
void demarer_cooldown(void);
void cooldown(float dt);
void ouvrir_OUT(void);
void dessin_out(float);
void close_out(void);
void charger_bunny(void);
void animer_bunny(float dt);
void difficulte1(float dt);
void difficulte2(float dt);
void difficulte3(float dt);

void confirmer_arret_open(void);
void confirmer_arret_close(void);
void bunny_demander_saut(void);

/*Clothe : */
/*fonctions : */
void ouvrir_clothe(void);
void dessin_clothe(void);
void close_clothe(void);
/*adam*/
#define MAX_SHIRTS  4
#define MAX_HATS    4
#define MAX_ANIMALS 4

typedef struct {
    float hunger, sleep, joy;
    int   food_count;
    int   is_sleeping;
    Uint64 sleep_start_ticks;
    Uint64 feed_effect_until;
    int   equipped_shirt;     /* 0 aucun, 1 bleu, 2 rouge, 3 vert */
    int   equipped_hat;       /* 0 aucun, 1 jaune, 2 violet, 3 noir */
    int   equipped_animal;    /* 0 lapin, 1 chat, 2 chien, 3 renard */
} PetState;

extern PetState mon_pet;

float clampf(float val, float min_val, float max_val);
void pet_init(PetState *pet);
void pet_feed(PetState *pet);
void pet_toggle_sleep(PetState *pet);
void pet_update(PetState *pet, float dt);
void pet_draw(SDL_Renderer *r, const PetState *pet, float cx, float cy);
void pet_draw_hud_overlay(SDL_Renderer *r, const PetState *pet, float win_w, float win_h);
void handle_click_dress_up(PetState *pet, SDL_FPoint souris);
/*fin adam*/



/* POMME : */
      /*fonctions : */
    void ouvrir_POMME(void);
    void dessin_POMME(void);
    void close_POMME(void);

/* List : */
    void ouvrir_list(void);
    void dessin_list(void);
    void close_list(void);

/* Shop : */
    void ouvrir_shop(void);
    void dessin_shop(void);
    void close_shop(void);
#endif