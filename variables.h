#ifndef ACCEUIL_H
#define ACCEUIL_H

#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#define vitesse 150.0f
#define vitesse_collect 120.0f
#define vitesse_progression_OUT 0.226f /*environ 30 min, a peine plus*/
#define DUREE_SUSPENDU 0.18f
#define Temps_cooldown 3600.0f /* en (s), donc 1h */
#define vitesse_sleep (399.0f / (6 * 3600)) /*cycles de 3h toutes les 6h, donc la barre atteint 0 toutes les 6h*/
#define vitesse_eat (399.0f / (8 * 3600)) /*l'ideal est de nourrir trois fois par jour, donc elle se remet a 0 toutes les 8h*/
#define vitesse_happy (399.0f / (12 * 3600)) /*12h pour arriver a 0*/
#define vitesse_vie (245.0f / (72 * 3600)) /*72h sans interaction tue le pet*/

/*les constantes meriem*/
#define POMO_MAX_HEURES          12     /* durée maximale qu'on peut choisir */
#define POMO_SECONDES_PAR_TOKEN  300    /* 1 token gagné par tranche de 5 minutes */

/* les trois états du pomodoro */
#define POMO_REGLAGE   0                /* l'utilisateur tape sa durée */
#define POMO_MARCHE    1                /* le chrono défile */
#define POMO_PAUSE     2                /* le chrono est arrêté en cours de route */
/*To-Do list : */
#define MAX_TACHES      15
#define LONGUEUR_TACHE  19      /* 18 caractères + le '\0' (taille de la police debug x2) */
#define RECOMPENSE      10      /* tokens gagnés par tâche terminée */
/* Mise en page de la fenêtre TO-DO (480 x 680) */
#define LISTE_X   20
#define LISTE_Y   125
#define LISTE_W   440
#define LISTE_H   330
#define LIGNE_H   46



extern int finni, arreter_out, run, pomme_ouvert,
       List_ouvert, shop_ouvert, out_ouvert,
       clothe_ouvert, promenade, bunny_frame, collected,
       difficulte, haut, cool, caught, finni_eat, finni_sleep,
       finni_happy, mood;
extern int popup_cooldown, vie;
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
void TIMER_OUT(void);
void set_mood(int *mood, SDL_FRect rec);

SDL_Texture *charger(SDL_Renderer *r, const char *fichier);

/* out : */
extern SDL_Texture *cooldown_non_finni_image, *Forground_out_image, *Forground_out_DUPP_image, *Fond_OUT_image, *Fond_OUT_DUPP_image, *progression_rose_carre_OUT_Image,
                   *progression_rose_OUT_fix_Image, *progression_rose_OUT_Image,
                   *Barre_de_dvp_vide_bleu_OUT_Image, *Quitter_out_Image,
                   *Fond_out_BG1__Image, *Fond_out_BG2__Image,
                   *Message_arret_promenade_image, *quitter_YES_image,
                   *quitter_NON_image, *finni_image, *bunny_walk_image[6],
                   *button_jump_image[2], *token_to_collect, *food_to_collect,
                   *difficulte_image[6], *back_button_image, *Got_reward_out_image,
                   *cercle_progression_barre_blanc, *carre_progression_barre_blanc,
                   *barre_fixe, *point_blanc_fixe, *point_blanc_mv, *icone_barre_eat_image, *icone_barre_sleep_image,
                   *icone_barre_happy_image[5], *barre_vie_vide_image, *point_vie_fix_image[2],
                   *carre_vie_image[2], *point_vie_mv_image[2], *coeur_vie_image[3];

extern SDL_FRect progression_rose_rose_OUT, progression_rose_OUT_fix, progression_rose_OUT,
                 Barre_de_dvp_vide_bleu_OUT, Quitter_out, Fond_out_BG1, Fond_out_BG2,
                 Fond_out, Forground_out, Forground_out_DUPP, Fond_DUPP_out, Message_arret_promenade,
                 quitter_NON, quitter_YES, finni_rec, bunny_walk, button_jump, to_collect_out,
                 easy, medium, high, back_button, Got_reward_out, progress, barre_progres_eat, barre_progres_sleep,
                 barre_progres_happy, progression_BLANC_EAT_fix, progression_BLANC_SLEEP_fix, progression_BLANC_HAPPY_fix, 
                 progression_BLANC_EAT_mv, progression_BLANC_SLEEP_mv, progression_BLANC_HAPPY_mv, carre_BLANC_EAT_mv,
                 carre_BLANC_SLEEP_mv, carre_BLANC_HAPPY_mv, icone_barre_eat, icone_barre_happy, icone_barre_sleep, barre_vie_vide, point_vie_fix,
                 carre_vie, point_vie_mv, coeur_vie, bunny_acceuil;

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
void progression_barre_inverse(const float v_progression, float dt, SDL_FRect *le_point, SDL_FRect *le_carre);
void update_barre(SDL_FRect *progression_BLANC_HAPPY_mv, SDL_FRect *carre_BLANC_HAPPY_mv, float incrementation);
void progression_barre_Vie(const float v_progression, float dt, SDL_FRect *point_mv, SDL_FRect *carre_mv, int *progres);
void update_barre_vie(SDL_FRect *point_mv, SDL_FRect *carre_mv, float incrementation, int *progres);

void confirmer_arret_open(void);
void confirmer_arret_close(void);
void bunny_demander_saut(void);

/*Clothe : */
/*fonctions : */
void ouvrir_clothe(void);
void dessin_clothe(void);
void close_clothe(void);



/* POMME : */
      /*fonctions : */
    void ouvrir_POMME(SDL_AudioStream *stream1, const Uint8 *wav_data1, Uint32 wav_len1);
    void dessin_POMME(void);
    void close_POMME(void);

/* List : */
    void ouvrir_list(SDL_AudioStream *stream1, const Uint8 *wav_data1, Uint32 wav_len1);
    void dessin_list(void);
    void close_list(void);

/* Shop : */
    void ouvrir_shop(void);
    void dessin_shop(void);
    void close_shop(void);

    /*variables meriem : */
    extern int pomo_etat, pomo_len[2], pomo_champ, pomo_duree_totale ;                              /* POMO_REGLAGE, POMO_MARCHE ou POMO_PAUSE */
    extern char pomo_saisie[2][3], texte[64];
    extern float pomo_reste;
    extern const float espace_bord_cpt_x;
    extern const SDL_FRect pomo_zone_heures, pomo_zone_minutes, pomo_bouton_start,
                 pomo_bouton_reset, cpt_tokens, cpt_food;

    extern SDL_Texture *lapin_Image,
        *tokens_list_Image,
        *tokens_pomodoro_Image,
        *fond_window_pomodoro;
    /* ======================================================================
     * Une tâche = un texte + "fait" + "payé" (pour ne pas gagner des tokens
     * en cochant/décochant en boucle).
     * ====================================================================== */
    typedef struct
    {
        char texte[LONGUEUR_TACHE];
        int  fait;
        int  paye;
    } Tache;

    typedef struct
    {
        int heurs;
        int  mins;
    } temps;

    /*fonctions meriem - prototypes : */
    void play_sound(SDL_AudioStream *stream, const Uint8 *data, Uint32 len);
    void dessiner_texte(SDL_Renderer *r, float x, float y, float echelle, const char *t);
    
    /* À appeler une fois dans main, avant la boucle. */
    void pomodoro_init(void);

    /* À appeler pour chaque événement quand la fenêtre Pomodoro est ouverte.
    * id_fenetre = SDL_GetWindowID(POMMODORO). */
    void pomodoro_evenement(SDL_Event event, Uint32 id_fenetre);

    /* À appeler à chaque image, fenêtre ouverte ou non.
    * Renvoie le nombre de tokens gagnés (0 tant que le chrono n'est pas fini). */
    int pomodoro_maj(float dt);

    /* Dessine le fond, les champs (ou le chrono) et les boutons.
    * N'appelle PAS SDL_RenderPresent : c'est main qui le fait ensuite. */
    void pomodoro_dessiner(SDL_Renderer *render, SDL_Texture *fond);

    /*to do list : */
    /* Remise à zéro (appelée une fois dans main) */
    void todo_init(void);

    /* Événements de la fenêtre TO-DO. Renvoie les tokens gagnés (0 si aucun). */
    int todo_evenement(SDL_Event event, Uint32 id_fenetre);

    /* Ajoute la tâche validée (Entrée ou bouton), une fois par image */
    void todo_maj(void);

    /* Dessin de toute la fenêtre TO-DO (sans SDL_RenderPresent) */
    void todo_dessiner(SDL_Renderer *render, int tokens, SDL_Texture *lapin, SDL_Texture *icone_tokens);


    /*naoufal : */
    void shop_evenement(const SDL_Event *e, int *tokens);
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
#endif