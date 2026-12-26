
#include <SDL3/SDL.h>

#define MAX_TACHES      50
#define LONGUEUR_TACHE  19      /* 18 caractères + le '\0' (taille de la police debug x2) */
#define RECOMPENSE      10      /* tokens gagnés par tâche terminée */

/* Remise à zéro (appelée une fois dans main) */
void todo_init(void);

/* Événements de la fenêtre TO-DO. Renvoie les tokens gagnés (0 si aucun). */
int todo_evenement(SDL_Event event, Uint32 id_fenetre);

/* Ajoute la tâche validée (Entrée ou bouton), une fois par image */
void todo_maj(void);

/* Dessin de toute la fenêtre TO-DO (sans SDL_RenderPresent) */
void todo_dessiner(SDL_Renderer *render, int tokens, SDL_Texture *lapin, SDL_Texture *icone_tokens);

