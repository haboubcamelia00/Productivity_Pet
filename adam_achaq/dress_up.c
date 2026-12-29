#include <stdio.h>
#include <SDL3/SDL.h>

#define MAX_SHIRTS  4
#define MAX_HATS    4
#define MAX_ANIMALS 4

/* --- Etat local (independant, bla conflit m3a variables.h) --- */
static SDL_Window   *dress_window   = NULL;
static SDL_Renderer *dress_renderer = NULL;
static int dress_ouvert             = 0;

static int equipped_shirt  = 1; // 0: Aucun, 1: Bleu, 2: Rouge, 3: Vert
static int equipped_hat    = 1; // 0: Aucun, 1: Jaune, 2: Violet, 3: Noir
static int equipped_animal = 0; // 0: Lapin, 1: Chat, 2: Chien, 3: Renard

/* --- Boutons de la fenetre DRESS-UP --- */
static const SDL_FRect BTN_CLOSE_DRESS = { 425.0f, 15.0f,  38.0f, 38.0f };
static const SDL_FRect BTN_SHIRT_PREV  = { 70.0f,  262.0f, 48.0f, 44.0f };
static const SDL_FRect BTN_SHIRT_NEXT  = { 362.0f, 262.0f, 48.0f, 44.0f };
static const SDL_FRect BTN_HAT_PREV    = { 70.0f,  325.0f, 48.0f, 44.0f };
static const SDL_FRect BTN_HAT_NEXT    = { 362.0f, 325.0f, 48.0f, 44.0f };
static const SDL_FRect BTN_ANIMAL_PREV = { 70.0f,  388.0f, 48.0f, 44.0f };
static const SDL_FRect BTN_ANIMAL_NEXT = { 362.0f, 388.0f, 48.0f, 44.0f };

/* --- Palettes de couleurs --- */
static const SDL_Color SHIRT_COLORS[MAX_SHIRTS] = {
    { 240, 244, 248, 255 }, // 0: Aucun
    { 95,  175, 255, 255 }, // 1: Bleu ciel
    { 255, 110, 110, 255 }, // 2: Rouge corail
    { 105, 210, 135, 255 }  // 3: Vert menthe
};

static const SDL_Color HAT_COLORS[MAX_HATS] = {
    { 240, 244, 248, 255 }, // 0: Aucun
    { 255, 205, 50,  255 }, // 1: Jaune/Or
    { 165, 115, 255, 255 }, // 2: Violet
    { 55,  60,  75,  255 }  // 3: Noir/Gris
};

static const SDL_Color ANIMAL_COLORS[MAX_ANIMALS] = {
    { 255, 255, 255, 255 }, // 0: Lapin (Blanc)
    { 195, 200, 210, 255 }, // 1: Chat (Gris doux)
    { 195, 145, 95,  255 }, // 2: Chien (Marron clair)
    { 240, 130, 55,  255 }  // 3: Renard (Orange)
};

/* --- Fonctions utilitaires de dessin --- */
static void fill_rect(SDL_Renderer *r, float x, float y, float w, float h, SDL_Color c)
{
    SDL_FRect rect = { x, y, w, h };
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    SDL_RenderFillRect(r, &rect);
}

static void draw_border(SDL_Renderer *r, float x, float y, float w, float h, SDL_Color c)
{
    SDL_FRect rect = { x, y, w, h };
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    SDL_RenderRect(r, &rect);
}

static void draw_arrow_button(SDL_Renderer *r, SDL_FRect b, int dir)
{
    fill_rect(r, b.x + 2, b.y + 3, b.w, b.h, (SDL_Color){185, 205, 225, 255});
    fill_rect(r, b.x, b.y, b.w, b.h, (SDL_Color){100, 155, 225, 255});
    draw_border(r, b.x, b.y, b.w, b.h, (SDL_Color){70, 120, 190, 255});

    float cx = b.x + b.w / 2.0f;
    float cy = b.y + b.h / 2.0f;
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    for (float off = -1.0f; off <= 1.0f; off += 0.5f) {
        if (dir < 0) {
            SDL_RenderLine(r, cx + 6 + off, cy - 10, cx - 6 + off, cy);
            SDL_RenderLine(r, cx - 6 + off, cy,      cx + 6 + off, cy + 10);
        } else {
            SDL_RenderLine(r, cx - 6 + off, cy - 10, cx + 6 + off, cy);
            SDL_RenderLine(r, cx + 6 + off, cy,      cx - 6 + off, cy + 10);
        }
    }
}

static void draw_dots(SDL_Renderer *r, float center_x, float y, int count, int active, SDL_Color active_col)
{
    float spacing = 16.0f;
    float start_x = center_x - ((count - 1) * spacing) / 2.0f;
    for (int i = 0; i < count; i++) {
        if (i == active) {
            fill_rect(r, start_x + i * spacing - 5, y - 5, 10, 10, active_col);
            draw_border(r, start_x + i * spacing - 5, y - 5, 10, 10, (SDL_Color){60, 70, 90, 255});
        } else {
            fill_rect(r, start_x + i * spacing - 3, y - 3, 6, 6, (SDL_Color){190, 205, 220, 255});
        }
    }
}

/* ============================================================
   FONCTION PRINCIPALE POUR DESSINER L'ANIMAL (accueil ou popup)
   ============================================================ */
void draw_current_pet(SDL_Renderer *r, float cx, float cy, int sleeping)
{
    if (!r) return;

    SDL_Color fur     = ANIMAL_COLORS[equipped_animal];
    SDL_Color white   = { 255, 255, 255, 255 };
    SDL_Color outline = { 130, 140, 155, 255 };
    SDL_Color pink    = { 255, 180, 195, 255 };
    SDL_Color dark    = { 40,  48,  65,  255 };

    // Wdenin 3la 7sab l'animal
    if (equipped_animal == 0) { // Lapin
        fill_rect(r, cx - 34, cy - 86, 22, 58, fur); draw_border(r, cx - 34, cy - 86, 22, 58, outline); fill_rect(r, cx - 28, cy - 76, 10, 38, pink);
        fill_rect(r, cx + 12, cy - 86, 22, 58, fur); draw_border(r, cx + 12, cy - 86, 22, 58, outline); fill_rect(r, cx + 18, cy - 76, 10, 38, pink);
    } else if (equipped_animal == 1) { // Chat
        fill_rect(r, cx - 42, cy - 60, 24, 28, fur); draw_border(r, cx - 42, cy - 60, 24, 28, outline); fill_rect(r, cx - 36, cy - 53, 12, 16, pink);
        fill_rect(r, cx + 18, cy - 60, 24, 28, fur); draw_border(r, cx + 18, cy - 60, 24, 28, outline); fill_rect(r, cx + 24, cy - 53, 12, 16, pink);
    } else if (equipped_animal == 2) { // Chien
        SDL_Color ear_col = { 135, 90, 55, 255 };
        fill_rect(r, cx - 60, cy - 26, 18, 48, ear_col); draw_border(r, cx - 60, cy - 26, 18, 48, outline);
        fill_rect(r, cx + 42, cy - 26, 18, 48, ear_col); draw_border(r, cx + 42, cy - 26, 18, 48, outline);
    } else { // Renard
        fill_rect(r, cx - 44, cy - 66, 26, 34, fur); draw_border(r, cx - 44, cy - 66, 26, 34, outline); fill_rect(r, cx - 44, cy - 66, 26, 10, dark);
        fill_rect(r, cx + 18, cy - 66, 26, 34, fur); draw_border(r, cx + 18, cy - 66, 26, 34, outline); fill_rect(r, cx + 18, cy - 66, 26, 10, dark);
    }

    // Pieds, Bras, Corps
    fill_rect(r, cx - 30, cy + 84, 24, 12, fur); draw_border(r, cx - 30, cy + 84, 24, 12, outline);
    fill_rect(r, cx + 6,  cy + 84, 24, 12, fur); draw_border(r, cx + 6,  cy + 84, 24, 12, outline);
    fill_rect(r, cx - 50, cy + 40, 16, 30, fur); draw_border(r, cx - 50, cy + 40, 16, 30, outline);
    fill_rect(r, cx + 34, cy + 40, 16, 30, fur); draw_border(r, cx + 34, cy + 40, 16, 30, outline);
    fill_rect(r, cx - 36, cy + 32, 72, 58, fur); draw_border(r, cx - 36, cy + 32, 72, 58, outline);

    // T-shirt
    if (equipped_shirt > 0) {
        SDL_Color sc = SHIRT_COLORS[equipped_shirt];
        SDL_Color sd = { (Uint8)(sc.r * 0.8), (Uint8)(sc.g * 0.8), (Uint8)(sc.b * 0.8), 255 };
        fill_rect(r, cx - 37, cy + 33, 74, 46, sc); draw_border(r, cx - 37, cy + 33, 74, 46, sd);
        fill_rect(r, cx - 51, cy + 36, 15, 22, sc); draw_border(r, cx - 51, cy + 36, 15, 22, sd);
        fill_rect(r, cx + 36, cy + 36, 15, 22, sc); draw_border(r, cx + 36, cy + 36, 15, 22, sd);
        fill_rect(r, cx - 14, cy + 33, 28, 8, white);
    }

    // Tete
    fill_rect(r, cx - 44, cy - 34, 88, 70, fur); draw_border(r, cx - 44, cy - 34, 88, 70, outline);

    // Joues biydin dial Renard
    if (equipped_animal == 3) {
        fill_rect(r, cx - 43, cy + 8, 28, 27, white);
        fill_rect(r, cx + 15, cy + 8, 28, 27, white);
    }

    // Chapeau
    if (equipped_hat > 0) {
        SDL_Color hc = HAT_COLORS[equipped_hat];
        SDL_Color hd = { (Uint8)(hc.r * 0.75), (Uint8)(hc.g * 0.75), (Uint8)(hc.b * 0.75), 255 };
        fill_rect(r, cx - 40, cy - 52, 80, 22, hc); draw_border(r, cx - 40, cy - 52, 80, 22, hd);
        fill_rect(r, cx - 48, cy - 34, 96, 8, hd);
    }

    // Yeux (mesdoudin ila sleeping == 1)
    if (sleeping) {
        fill_rect(r, cx - 26, cy, 16, 4, dark);
        fill_rect(r, cx + 10, cy, 16, 4, dark);
    } else {
        fill_rect(r, cx - 24, cy - 6, 12, 14, dark); fill_rect(r, cx - 22, cy - 4, 4, 4, white);
        fill_rect(r, cx + 12, cy - 6, 12, 14, dark); fill_rect(r, cx + 14, cy - 4, 4, 4, white);
    }

    // Joues roses + nez + details
    fill_rect(r, cx - 34, cy + 8, 12, 7, pink);
    fill_rect(r, cx + 22, cy + 8, 12, 7, pink);
    SDL_Color nose_col = (equipped_animal == 0) ? (SDL_Color){255, 130, 155, 255} : dark;
    fill_rect(r, cx - 5, cy + 6, 10, 7, nose_col);
    SDL_SetRenderDrawColor(r, 70, 75, 95, 255);
    SDL_RenderLine(r, cx, cy + 13, cx - 5, cy + 19);
    SDL_RenderLine(r, cx, cy + 13, cx + 5, cy + 19);

    if (equipped_animal == 1) { // Moustaches chat
        SDL_RenderLine(r, cx - 18, cy + 10, cx - 38, cy + 8);
        SDL_RenderLine(r, cx - 18, cy + 14, cx - 38, cy + 17);
        SDL_RenderLine(r, cx + 18, cy + 10, cx + 38, cy + 8);
        SDL_RenderLine(r, cx + 18, cy + 14, cx + 38, cy + 17);
    } else if (equipped_animal == 2) { // Lsan chien
        fill_rect(r, cx - 4, cy + 16, 8, 10, (SDL_Color){255, 120, 140, 255});
    }
}

/* ============================================================
   GESTION DE LA FENETRE DRESS-UP
   ============================================================ */
void ouvrir_dress_up(void)
{
    if (dress_ouvert) return;
    dress_window = SDL_CreateWindow("DRESS-UP :", 480, 470, 0);
    if (!dress_window) {
        printf("erreur window dress_up : %s\n", SDL_GetError());
        return;
    }
    dress_renderer = SDL_CreateRenderer(dress_window, NULL);
    if (!dress_renderer) {
        printf("erreur renderer dress_up : %s\n", SDL_GetError());
        SDL_DestroyWindow(dress_window);
        dress_window = NULL;
        return;
    }
    dress_ouvert = 1;
}

void close_dress_up(void)
{
    if (dress_renderer) SDL_DestroyRenderer(dress_renderer);
    if (dress_window)   SDL_DestroyWindow(dress_window);
    dress_window   = NULL;
    dress_renderer = NULL;
    dress_ouvert   = 0;
}

int is_dress_up_open(void)
{
    return dress_ouvert;
}

SDL_WindowID get_dress_up_window_id(void)
{
    return dress_window ? SDL_GetWindowID(dress_window) : 0;
}

void handle_click_dress_up(SDL_FPoint souris)
{
    if (!dress_ouvert) return;

    if (SDL_PointInRectFloat(&souris, &BTN_CLOSE_DRESS)) {
        close_dress_up();
    } else if (SDL_PointInRectFloat(&souris, &BTN_SHIRT_PREV)) {
        equipped_shirt = (equipped_shirt - 1 + MAX_SHIRTS) % MAX_SHIRTS;
    } else if (SDL_PointInRectFloat(&souris, &BTN_SHIRT_NEXT)) {
        equipped_shirt = (equipped_shirt + 1) % MAX_SHIRTS;
    } else if (SDL_PointInRectFloat(&souris, &BTN_HAT_PREV)) {
        equipped_hat = (equipped_hat - 1 + MAX_HATS) % MAX_HATS;
    } else if (SDL_PointInRectFloat(&souris, &BTN_HAT_NEXT)) {
        equipped_hat = (equipped_hat + 1) % MAX_HATS;
    } else if (SDL_PointInRectFloat(&souris, &BTN_ANIMAL_PREV)) {
        equipped_animal = (equipped_animal - 1 + MAX_ANIMALS) % MAX_ANIMALS;
    } else if (SDL_PointInRectFloat(&souris, &BTN_ANIMAL_NEXT)) {
        equipped_animal = (equipped_animal + 1) % MAX_ANIMALS;
    }
}

void dessin_dress_up(void)
{
    if (!dress_ouvert || !dress_renderer) return;

    // 1. Fond pastel + scene centrale
    fill_rect(dress_renderer, 0, 0, 480, 470, (SDL_Color){222, 237, 252, 255});
    fill_rect(dress_renderer, 0, 0, 480, 68, (SDL_Color){196, 222, 248, 255});

    fill_rect(dress_renderer, 118, 23, 248, 218, (SDL_Color){190, 210, 230, 255});
    fill_rect(dress_renderer, 115, 20, 248, 218, (SDL_Color){250, 253, 255, 255});
    draw_border(dress_renderer, 115, 20, 248, 218, (SDL_Color){165, 195, 225, 255});
    fill_rect(dress_renderer, 185, 212, 110, 12, (SDL_Color){215, 230, 245, 255});

    // 2. Bouton Fermer (X)
    fill_rect(dress_renderer, BTN_CLOSE_DRESS.x, BTN_CLOSE_DRESS.y, BTN_CLOSE_DRESS.w, BTN_CLOSE_DRESS.h, (SDL_Color){235, 95, 95, 255});
    draw_border(dress_renderer, BTN_CLOSE_DRESS.x, BTN_CLOSE_DRESS.y, BTN_CLOSE_DRESS.w, BTN_CLOSE_DRESS.h, (SDL_Color){190, 65, 65, 255});
    SDL_SetRenderDrawColor(dress_renderer, 255, 255, 255, 255);
    for (float off = -1.0f; off <= 1.0f; off += 0.5f) {
        SDL_RenderLine(dress_renderer, BTN_CLOSE_DRESS.x + 11 + off, BTN_CLOSE_DRESS.y + 11,
                                       BTN_CLOSE_DRESS.x + 27 + off, BTN_CLOSE_DRESS.y + 27);
        SDL_RenderLine(dress_renderer, BTN_CLOSE_DRESS.x + 27 + off, BTN_CLOSE_DRESS.y + 11,
                                       BTN_CLOSE_DRESS.x + 11 + off, BTN_CLOSE_DRESS.y + 27);
    }

    // 3. Animal actuel au centre
    draw_current_pet(dress_renderer, 240.0f, 122.0f, 0);

    // 4. Ligne 1 : T-SHIRT
    draw_arrow_button(dress_renderer, BTN_SHIRT_PREV, -1);
    draw_arrow_button(dress_renderer, BTN_SHIRT_NEXT, +1);
    fill_rect(dress_renderer, 148, 262, 184, 44, (SDL_Color){250, 253, 255, 255});
    draw_border(dress_renderer, 148, 262, 184, 44, (SDL_Color){165, 195, 225, 255});
    SDL_Color sc = SHIRT_COLORS[equipped_shirt];
    fill_rect(dress_renderer, 226, 272, 28, 22, sc);
    fill_rect(dress_renderer, 218, 274, 8,  10, sc);
    fill_rect(dress_renderer, 254, 274, 8,  10, sc);
    draw_border(dress_renderer, 226, 272, 28, 22, (SDL_Color){110, 125, 145, 255});
    draw_dots(dress_renderer, 240.0f, 300.0f, MAX_SHIRTS, equipped_shirt, sc);

    // 5. Ligne 2 : CHAPEAU
    draw_arrow_button(dress_renderer, BTN_HAT_PREV, -1);
    draw_arrow_button(dress_renderer, BTN_HAT_NEXT, +1);
    fill_rect(dress_renderer, 148, 325, 184, 44, (SDL_Color){250, 253, 255, 255});
    draw_border(dress_renderer, 148, 325, 184, 44, (SDL_Color){165, 195, 225, 255});
    SDL_Color hc = HAT_COLORS[equipped_hat];
    fill_rect(dress_renderer, 222, 335, 36, 14, hc);
    fill_rect(dress_renderer, 216, 347, 48, 5,  (SDL_Color){(Uint8)(hc.r * 0.8), (Uint8)(hc.g * 0.8), (Uint8)(hc.b * 0.8), 255});
    draw_border(dress_renderer, 222, 335, 36, 14, (SDL_Color){110, 125, 145, 255});
    draw_dots(dress_renderer, 240.0f, 363.0f, MAX_HATS, equipped_hat, hc);

    // 6. Ligne 3 : ANIMAL (Lapin / Chat / Chien / Renard)
    draw_arrow_button(dress_renderer, BTN_ANIMAL_PREV, -1);
    draw_arrow_button(dress_renderer, BTN_ANIMAL_NEXT, +1);
    fill_rect(dress_renderer, 148, 388, 184, 44, (SDL_Color){250, 253, 255, 255});
    draw_border(dress_renderer, 148, 388, 184, 44, (SDL_Color){165, 195, 225, 255});
    SDL_Color fur = ANIMAL_COLORS[equipped_animal];
    SDL_Color dark = { 40, 48, 65, 255 };
    SDL_Color outline = { 130, 140, 155, 255 };
    fill_rect(dress_renderer, 228, 398, 24, 18, fur);
    draw_border(dress_renderer, 228, 398, 24, 18, outline);
    fill_rect(dress_renderer, 232, 404, 4, 4, dark);
    fill_rect(dress_renderer, 244, 404, 4, 4, dark);
    draw_dots(dress_renderer, 240.0f, 426.0f, MAX_ANIMALS, equipped_animal, fur);

    SDL_RenderPresent(dress_renderer);
}
