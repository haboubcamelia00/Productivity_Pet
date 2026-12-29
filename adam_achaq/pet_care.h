#ifndef PET_CARE_H
#define PET_CARE_H

#include <SDL3/SDL.h>

#define MAX_SHIRTS  4
#define MAX_HATS    4
#define MAX_ANIMALS 4

/* Etat global du pet */
typedef struct {
    float hunger;            // Satiete (0.0f -> 100.0f)
    float sleep;             // Sommeil / Energie (0.0f -> 100.0f)
    float joy;               // Joie (0.0f -> 100.0f)

    int   food_count;        // Nombre de carottes disponibles
    int   is_sleeping;       // 0 = reveille, 1 = dort

    Uint64 sleep_start_ticks; // Debut du cycle de sommeil (SDL_GetTicks)
    Uint64 feed_effect_until; // Fin d'affichage de la carotte (1s)

    // Dress-Up
    int   equipped_shirt;    // 0: Aucun, 1: Bleu, 2: Rouge, 3: Vert
    int   equipped_hat;      // 0: Aucun, 1: Jaune, 2: Violet, 3: Noir
    int   equipped_animal;   // 0: Lapin, 1: Chat, 2: Chien, 3: Renard
} PetState;

/* Utilitaire */
float clampf(float val, float min_val, float max_val);

/* Initialisation et mise a jour (A & B) */
void pet_init(PetState *pet);
void pet_feed(PetState *pet);
void pet_toggle_sleep(PetState *pet);
void pet_update(PetState *pet, float dt);

/* Rendu sur la page d'accueil (Animal + Voile nuit + Carotte) */
void pet_draw(SDL_Renderer *r, const PetState *pet, float cx, float cy);
void pet_draw_hud_overlay(SDL_Renderer *r, const PetState *pet, float win_w, float win_h);

/* Fenetre Dress-Up (C) */
void ouvrir_dress_up(void);
void close_dress_up(void);
int  is_dress_up_open(void);
SDL_WindowID get_dress_up_window_id(void);
void handle_click_dress_up(PetState *pet, SDL_FPoint souris);
void dessin_dress_up(const PetState *pet);

#endif /* PET_CARE_H */
