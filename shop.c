
#include "variables.h"
#include <stdio.h>
#include <string.h>
#include <SDL3/SDL.h>
 
#define LARGEUR_ECRAN 800
#define HAUTEUR_ECRAN 600
#define NB_CATEGORIES 3
#define MAX_ARTICLES 24
 
typedef enum { VUE_BOUTIQUE, VUE_DETAIL } Vue;
 
typedef struct {
    char nom[24];
    int prix;
    SDL_Texture *image;
} Article;
 
typedef struct {
    const char *nom;
    SDL_Color couleur;
    int colonnes;
    int nb_articles;
    int page;
    SDL_Texture *icone;
    Article articles[MAX_ARTICLES];
} Categorie;
 
typedef struct {
    Categorie categories[NB_CATEGORIES];
    Vue vue;
    int cat;
    int art;
    int solde;
    bool ouverte;
    char message[32];
    Uint64 message_fin;
    float souris_x;
    float souris_y;
} Boutique;
 
static Boutique boutique;
 
static const SDL_Color COUL_FOND = {25, 30, 45, 255};
static const SDL_Color COUL_FENETRE = {200, 238, 253, 255};
static const SDL_Color COUL_ENTETE = {140, 210, 236, 255};
static const SDL_Color COUL_INTERIEUR = {234, 248, 254, 255};
static const SDL_Color COUL_BOUTON = {166, 203, 220, 255};
static const SDL_Color COUL_FLECHE = {186, 224, 240, 255};
static const SDL_Color COUL_PIECE = {100, 160, 200, 255};
static const SDL_Color COUL_BLANC = {255, 255, 255, 255};
static const SDL_Color COUL_TEXTE = {40, 70, 95, 255};
 
static SDL_FRect rect(float x, float y, float w, float h)
{
    SDL_FRect f = {x, y, w, h};
    return f;
}
 
static bool dans(SDL_FRect f, SDL_FPoint p)
{
    return p.x >= f.x && p.x < f.x + f.w && p.y >= f.y && p.y < f.y + f.h;
}
 
static bool survole(const Boutique *b, SDL_FRect f)
{
    SDL_FPoint p = {b->souris_x, b->souris_y};
    return dans(f, p);
}
 
static float ligne_y(int c) { return 126.0f + 142.0f * c; }
static SDL_FRect rect_fenetre(void) { return rect(30, 30, 740, 540); }
static SDL_FRect rect_entete(void) { return rect(30, 30, 740, 64); }
static SDL_FRect rect_interieur(void) { return rect(50, 114, 700, 436); }
static SDL_FRect rect_croix(void) { return rect(710, 39, 46, 46); }
static SDL_FRect rect_icone(int c) { return rect(64, ligne_y(c) + 30, 64, 64); }
 
static SDL_FRect rect_case(int c, int colonnes, int k)
{
    return rect(150.0f + (k % colonnes) * 68.0f, ligne_y(c) + (k / colonnes) * 68.0f, 56, 56);
}
 
static SDL_FRect rect_fleche_categorie(int c, int colonnes)
{
    return rect(150.0f + colonnes * 68.0f + 12.0f, ligne_y(c) + 68.0f, 56, 56);
}
 
static SDL_FRect rect_panneau(void) { return rect(190, 110, 420, 380); }
static SDL_FRect rect_entete_detail(void) { return rect(190, 110, 420, 50); }
static SDL_FRect rect_croix_detail(void) { return rect(560, 117, 36, 36); }
static SDL_FRect rect_retour(void) { return rect(206, 176, 96, 36); }
static SDL_FRect rect_acheter(void) { return rect(474, 170, 120, 46); }
static SDL_FRect rect_visuel_detail(void) { return rect(320, 235, 160, 160); }
static SDL_FRect rect_fleche_prec(void) { return rect(206, 290, 46, 46); }
static SDL_FRect rect_fleche_suiv(void) { return rect(548, 290, 46, 46); }
 
static void achat_effectue(int cat, int art)
{
    (void)cat;
    (void)art;
}
 
static void categorie_init(Categorie *c, const char *nom, SDL_Color couleur,
                           int colonnes, int nb_articles, int prix_base)
{
    c->nom = nom;
    c->couleur = couleur;
    c->colonnes = colonnes;
    c->nb_articles = nb_articles;
    c->page = 0;
    c->icone = NULL;
    for (int i = 0; i < nb_articles; i++) {
        snprintf(c->articles[i].nom, sizeof(c->articles[i].nom), "%s %d", nom, i + 1);
        c->articles[i].prix = prix_base + 5 * (i % 5);
        c->articles[i].image = NULL;
    }
}
 
static void boutique_init(Boutique *b)
{
    SDL_Color c_tshirt = {127, 167, 193, 255};
    SDL_Color c_casquette = {150, 190, 205, 255};
    SDL_Color c_carotte = {110, 165, 175, 255};
 
    memset(b, 0, sizeof(*b));
    categorie_init(&b->categories[0], "T-shirt", c_tshirt, 4, 16, 120);
    categorie_init(&b->categories[1], "Casquette", c_casquette, 4, 16, 80);
    categorie_init(&b->categories[2], "Carotte", c_carotte, 5, 20, 15);
    b->vue = VUE_BOUTIQUE;
    b->ouverte = true;
}
 
static void clic_boutique(Boutique *b, SDL_FPoint p)
{
    if (dans(rect_croix(), p)) {
        b->ouverte = false;
        return;
    }
    for (int c = 0; c < NB_CATEGORIES; c++) {
        Categorie *cat = &b->categories[c];
        int par_page = cat->colonnes * 2;
        if (dans(rect_fleche_categorie(c, cat->colonnes), p)) {
            int nb_pages = (cat->nb_articles + par_page - 1) / par_page;
            cat->page = (cat->page + 1) % nb_pages;
            return;
        }
        for (int k = 0; k < par_page; k++) {
            int idx = cat->page * par_page + k;
            if (idx >= cat->nb_articles) break;
            if (dans(rect_case(c, cat->colonnes, k), p)) {
                b->cat = c;
                b->art = idx;
                b->vue = VUE_DETAIL;
                b->message[0] = '\0';
                return;
            }
        }
    }
}
 
static void clic_detail(Boutique *b, SDL_FPoint p)
{
    Categorie *cat = &b->categories[b->cat];
 
    if (dans(rect_croix_detail(), p)) {
        b->ouverte = false;
    } else if (dans(rect_retour(), p)) {
        b->vue = VUE_BOUTIQUE;
        b->message[0] = '\0';
    } else if (dans(rect_fleche_prec(), p)) {
        b->art = (b->art + cat->nb_articles - 1) % cat->nb_articles;
        b->message[0] = '\0';
    } else if (dans(rect_fleche_suiv(), p)) {
        b->art = (b->art + 1) % cat->nb_articles;
        b->message[0] = '\0';
    } else if (dans(rect_acheter(), p)) {
        Article *a = &cat->articles[b->art];
        if (b->solde >= a->prix) {
            b->solde -= a->prix;
            snprintf(b->message, sizeof(b->message), "ACHAT REUSSI");
            achat_effectue(b->cat, b->art);
        } else {
            snprintf(b->message, sizeof(b->message), "SOLDE INSUFFISANT");
        }
        b->message_fin = SDL_GetTicks() + 1500;
    }
}
 
static void shop_texte(SDL_Renderer *r, float x, float y, float echelle, SDL_Color c, const char *t)
{
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
    dessiner_texte(r, x, y, echelle, t);
}
 
static void texte_centre(SDL_Renderer *r, SDL_FRect f, float echelle, SDL_Color c, const char *t)
{
    float taille = SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * echelle;
    float w = (float)strlen(t) * taille;
    shop_texte(r, f.x + (f.w - w) / 2, f.y + (f.h - taille) / 2, echelle, c, t);
}
 
static void remplir(SDL_Renderer *r, SDL_FRect f, SDL_Color c)
{
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
    SDL_RenderFillRect(r, &f);
}
 
static Uint8 eclaircir(Uint8 v)
{
    return v > 230 ? 255 : (Uint8)(v + 25);
}
 
static void bouton(SDL_Renderer *r, const Boutique *b, SDL_FRect f, SDL_Color c,
                   const char *t, float echelle, SDL_Color couleur_texte)
{
    if (survole(b, f)) {
        c.r = eclaircir(c.r);
        c.g = eclaircir(c.g);
        c.b = eclaircir(c.b);
    }
    remplir(r, f, c);
    texte_centre(r, f, echelle, couleur_texte, t);
}
 
static void visuel(SDL_Renderer *r, SDL_FRect f, SDL_Texture *image, SDL_Color couleur)
{
    if (image)
        SDL_RenderTexture(r, image, NULL, &f);
    else
        remplir(r, f, couleur);
}
 
static void afficher_boutique(SDL_Renderer *r, const Boutique *b)
{
    remplir(r, rect_fenetre(), COUL_FENETRE);
    remplir(r, rect_entete(), COUL_ENTETE);
    shop_texte(r, 54, 46, 4, COUL_BLANC, "SHOP");
    bouton(r, b, rect_croix(), COUL_ENTETE, "X", 3, COUL_BLANC);
    remplir(r, rect_interieur(), COUL_INTERIEUR);
 
    for (int c = 0; c < NB_CATEGORIES; c++) {
        const Categorie *cat = &b->categories[c];
        int par_page = cat->colonnes * 2;
 
        visuel(r, rect_icone(c), cat->icone, cat->couleur);
 
        for (int k = 0; k < par_page; k++) {
            int idx = cat->page * par_page + k;
            if (idx >= cat->nb_articles) break;
 
            SDL_FRect f = rect_case(c, cat->colonnes, k);
            SDL_Color coul = cat->couleur;
            if (survole(b, f)) {
                coul.r = eclaircir(coul.r);
                coul.g = eclaircir(coul.g);
                coul.b = eclaircir(coul.b);
            }
            visuel(r, f, cat->articles[idx].image, coul);
 
            if (!cat->articles[idx].image) {
                char num[8];
                snprintf(num, sizeof(num), "%d", idx + 1);
                shop_texte(r, f.x + 4, f.y + 4, 1, COUL_BLANC, num);
            }
        }
        bouton(r, b, rect_fleche_categorie(c, cat->colonnes), COUL_FLECHE, ">", 4, COUL_BLANC);
    }
}
 
static void afficher_ligne_valeur(SDL_Renderer *r, float y, const char *libelle, int valeur)
{
    char nombre[16];
    snprintf(nombre, sizeof(nombre), "%d", valeur);
    shop_texte(r, 210, y, 2, COUL_TEXTE, libelle);
    shop_texte(r, 350, y, 2, COUL_TEXTE, nombre);
    remplir(r, rect(350 + (float)strlen(nombre) * 16 + 10, y - 1, 18, 18), COUL_PIECE);
}
 
static void afficher_detail(SDL_Renderer *r, const Boutique *b)
{
    const Categorie *cat = &b->categories[b->cat];
    const Article *a = &cat->articles[b->art];
 
    remplir(r, rect_panneau(), COUL_FENETRE);
    remplir(r, rect_entete_detail(), COUL_ENTETE);
    shop_texte(r, 206, 123, 3, COUL_BLANC, "SHOP");
    bouton(r, b, rect_croix_detail(), COUL_ENTETE, "X", 2, COUL_BLANC);
 
    bouton(r, b, rect_retour(), COUL_BOUTON, "BACK", 2, COUL_BLANC);
    bouton(r, b, rect_acheter(), COUL_BOUTON, "BUY", 3, COUL_BLANC);
 
    visuel(r, rect_visuel_detail(), a->image, cat->couleur);
    bouton(r, b, rect_fleche_prec(), COUL_FLECHE, "<", 3, COUL_BLANC);
    bouton(r, b, rect_fleche_suiv(), COUL_FLECHE, ">", 3, COUL_BLANC);
 
    afficher_ligne_valeur(r, 420, "PRIX", a->prix);
    afficher_ligne_valeur(r, 448, "BALANCE", b->solde);
 
    if (b->message[0] != '\0' && SDL_GetTicks() < b->message_fin)
        shop_texte(r, 464, 222, 1, COUL_TEXTE, b->message);
}
 
/* ===== Fonctions appelees par le main ===== */
 
void ouvrir_shop(void)
{
    pop_up = SDL_CreateWindow("Shop :", 480, 400, SDL_WINDOW_BORDERLESS | SDL_WINDOW_ALWAYS_ON_TOP);
    renderPopup = SDL_CreateRenderer(pop_up, NULL);
    /* la boutique est dessinee en 800x600 puis reduite a la taille de la popup */
    SDL_SetRenderLogicalPresentation(renderPopup, LARGEUR_ECRAN, HAUTEUR_ECRAN,
                                     SDL_LOGICAL_PRESENTATION_LETTERBOX);
    boutique_init(&boutique);
    shop_ouvert = 1;
}
 
void close_shop(void)
{
    SDL_DestroyRenderer(renderPopup);
    SDL_DestroyWindow(pop_up);
    pop_up = NULL;
    renderPopup = NULL;
    shop_ouvert = 0;
}
 
void shop_evenement(const SDL_Event *e, int *tokens)
{
    SDL_Event copie = *e;
    SDL_WindowID id = SDL_GetWindowID(pop_up);
 
    boutique.solde = *tokens;   /* le solde du shop = les tokens du jeu */
 
    if (copie.type == SDL_EVENT_MOUSE_MOTION && copie.motion.windowID == id) {
        SDL_ConvertEventToRenderCoordinates(renderPopup, &copie);
        boutique.souris_x = copie.motion.x;
        boutique.souris_y = copie.motion.y;
    } else if (copie.type == SDL_EVENT_MOUSE_BUTTON_DOWN && copie.button.windowID == id
               && copie.button.button == SDL_BUTTON_LEFT) {
        SDL_ConvertEventToRenderCoordinates(renderPopup, &copie);
        SDL_FPoint p = {copie.button.x, copie.button.y};
        if (boutique.vue == VUE_BOUTIQUE)
            clic_boutique(&boutique, p);
        else
            clic_detail(&boutique, p);
 
        *tokens = boutique.solde;
        if (!boutique.ouverte) close_shop();   /* clic sur le X */
    }
}
 
void dessin_shop(void)
{
    SDL_SetRenderDrawColor(renderPopup, COUL_FOND.r, COUL_FOND.g, COUL_FOND.b, 255);
    SDL_RenderClear(renderPopup);
 
    if (boutique.vue == VUE_BOUTIQUE)
        afficher_boutique(renderPopup, &boutique);
    else
        afficher_detail(renderPopup, &boutique);
 
    SDL_RenderPresent(renderPopup);
}