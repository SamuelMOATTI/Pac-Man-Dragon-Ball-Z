/*
 * menu.c - Menu principal Pac-Man (SDL2 + SDL2_image + SDL2_ttf)
 *
 * Compilation (macOS, Homebrew) :
 *   brew install sdl2 sdl2_image sdl2_ttf
 *   gcc menu.c -o menu $(pkg-config --cflags --libs sdl2 SDL2_image SDL2_ttf)
 *
 * Fichiers attendus dans le dossier d'exécution : logo.png
 * (optionnel : font.ttf pour utiliser ta propre police)
 *
 * Intégration dans ton jeu : compile avec -DMENU_NO_MAIN et appelle
 * menu_principal() depuis ton propre main().
 */

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <stdio.h>

#define WIN_W   900
#define WIN_H   740
#define BTN_W   320
#define BTN_H   60
#define BTN_GAP 20

typedef enum { ACTION_JOUER, ACTION_REGLES, ACTION_QUITTER } Action;

typedef struct {
    SDL_Rect    rect;
    const char *label;
    Action      action;
} Button;

typedef struct {
    TTF_Font *titre;
    TTF_Font *bouton;
    TTF_Font *texte;
} Fonts;

static const SDL_Color BLANC = {255, 255, 255, 255};
static const SDL_Color OR    = {255, 200,   0, 255};
static const SDL_Color SOMBRE = {20,  20,  40, 255};

/* ---------- Utilitaires ---------- */

static TTF_Font *charger_police(int taille)
{
    const char *chemins[] = {
        "font.ttf",
        "/System/Library/Fonts/Supplemental/Arial Bold.ttf",
        "/Library/Fonts/Arial Bold.ttf",
        "/System/Library/Fonts/Helvetica.ttc",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };
    for (size_t i = 0; i < sizeof(chemins) / sizeof(chemins[0]); i++) {
        TTF_Font *f = TTF_OpenFont(chemins[i], taille);
        if (f) return f;
    }
    return NULL;
}

/* Dessine du texte ; si centre != 0, (x, y) est le centre du texte. */
static void dessiner_texte(SDL_Renderer *r, TTF_Font *font, const char *txt,
                           SDL_Color c, int x, int y, int centre)
{
    SDL_Surface *s = TTF_RenderUTF8_Blended(font, txt, c);
    if (!s) return;
    SDL_Texture *t = SDL_CreateTextureFromSurface(r, s);
    SDL_Rect dst = { x, y, s->w, s->h };
    if (centre) {
        dst.x = x - s->w / 2;
        dst.y = y - s->h / 2;
    }
    SDL_RenderCopy(r, t, NULL, &dst);
    SDL_DestroyTexture(t);
    SDL_FreeSurface(s);
}

static int point_dans_rect(int x, int y, const SDL_Rect *r)
{
    return x >= r->x && x < r->x + r->w && y >= r->y && y < r->y + r->h;
}

static void dessiner_fond(SDL_Renderer *r)
{
    SDL_SetRenderDrawColor(r, 13, 22, 48, 255);
    SDL_RenderClear(r);
}

static void dessiner_bouton(SDL_Renderer *r, Fonts *f, const Button *b, int selectionne)
{
    /* Bordure dorée (3 px) */
    SDL_SetRenderDrawColor(r, OR.r, OR.g, OR.b, 255);
    SDL_RenderFillRect(r, &b->rect);

    /* Intérieur */
    SDL_Rect in = { b->rect.x + 3, b->rect.y + 3, b->rect.w - 6, b->rect.h - 6 };
    if (selectionne)
        SDL_SetRenderDrawColor(r, 255, 150, 0, 255);
    else
        SDL_SetRenderDrawColor(r, 25, 35, 75, 255);
    SDL_RenderFillRect(r, &in);

    dessiner_texte(r, f->bouton, b->label, selectionne ? SOMBRE : BLANC,
                   b->rect.x + b->rect.w / 2, b->rect.y + b->rect.h / 2, 1);
}

/* ---------- Écran des règles ---------- */
/* Retourne 1 pour revenir au menu, 0 si la fenêtre a été fermée. */

static int ecran_regles(SDL_Renderer *r, Fonts *f)
{
    const char *lignes[] = {
        "Flèches ou ZQSD : déplacer Pac-Man",
        "Mange toutes les pac-gommes pour finir le niveau.",
        "Les super pac-gommes rendent les fantômes vulnérables.",
        "Évite les fantômes : un contact te fait perdre une vie.",
        "Plus tu manges de fantômes d'affilée, plus tu marques !",
        "Échap : mettre le jeu en pause / retour au menu"
    };
    int nb = (int)(sizeof(lignes) / sizeof(lignes[0]));
    SDL_Rect retour = { (WIN_W - BTN_W) / 2, WIN_H - 120, BTN_W, BTN_H };
    Button bt = { retour, "RETOUR", ACTION_JOUER };
    int survol = 1;

    SDL_Event e;
    while (1) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) return 0;
            if (e.type == SDL_KEYDOWN) {
                SDL_Keycode k = e.key.keysym.sym;
                if (k == SDLK_ESCAPE || k == SDLK_RETURN || k == SDLK_SPACE)
                    return 1;
            }
            if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT
                && point_dans_rect(e.button.x, e.button.y, &retour))
                return 1;
        }

        dessiner_fond(r);
        dessiner_texte(r, f->titre, "RÈGLES DU JEU", OR, WIN_W / 2, 90, 1);
        for (int i = 0; i < nb; i++)
            dessiner_texte(r, f->texte, lignes[i], BLANC, WIN_W / 2, 200 + i * 55, 1);
        dessiner_bouton(r, f, &bt, survol);
        SDL_RenderPresent(r);
        SDL_Delay(16);
    }
}

/* ---------- Menu principal ---------- */

Action menu_principal(SDL_Renderer *r, SDL_Texture *logo, Fonts *f)
{
    int lw, lh;
    SDL_QueryTexture(logo, NULL, NULL, &lw, &lh);
    int dw = 760;
    int dh = dw * lh / lw;
    SDL_Rect logo_rect = { (WIN_W - dw) / 2, 20, dw, dh };

    Button btns[3] = {
        { {0}, "JOUER",   ACTION_JOUER   },
        { {0}, "RÈGLES",  ACTION_REGLES  },
        { {0}, "QUITTER", ACTION_QUITTER }
    };
    int y0 = logo_rect.y + dh + 30;
    for (int i = 0; i < 3; i++) {
        btns[i].rect.x = (WIN_W - BTN_W) / 2;
        btns[i].rect.y = y0 + i * (BTN_H + BTN_GAP);
        btns[i].rect.w = BTN_W;
        btns[i].rect.h = BTN_H;
    }

    int sel = 0;
    SDL_Event e;
    while (1) {
        int activer = -1;

        while (SDL_PollEvent(&e)) {
            switch (e.type) {
            case SDL_QUIT:
                return ACTION_QUITTER;

            case SDL_MOUSEMOTION:
                for (int i = 0; i < 3; i++)
                    if (point_dans_rect(e.motion.x, e.motion.y, &btns[i].rect))
                        sel = i;
                break;

            case SDL_MOUSEBUTTONDOWN:
                if (e.button.button == SDL_BUTTON_LEFT)
                    for (int i = 0; i < 3; i++)
                        if (point_dans_rect(e.button.x, e.button.y, &btns[i].rect))
                            activer = i;
                break;

            case SDL_KEYDOWN:
                switch (e.key.keysym.sym) {
                case SDLK_UP:
                case SDLK_z:
                    sel = (sel + 2) % 3;
                    break;
                case SDLK_DOWN:
                case SDLK_s:
                    sel = (sel + 1) % 3;
                    break;
                case SDLK_RETURN:
                case SDLK_KP_ENTER:
                case SDLK_SPACE:
                    activer = sel;
                    break;
                case SDLK_ESCAPE:
                    return ACTION_QUITTER;
                }
                break;
            }
        }

        if (activer >= 0) {
            if (btns[activer].action == ACTION_REGLES) {
                if (!ecran_regles(r, f)) return ACTION_QUITTER;
            } else {
                return btns[activer].action;
            }
        }

        dessiner_fond(r);
        SDL_RenderCopy(r, logo, NULL, &logo_rect);
        for (int i = 0; i < 3; i++)
            dessiner_bouton(r, f, &btns[i], i == sel);
        SDL_RenderPresent(r);
        SDL_Delay(16);
    }
}

/* ---------- main (test autonome) ---------- */

#ifndef MENU_NO_MAIN
int main(int argc, char *argv[])
{
    (void)argc; (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        fprintf(stderr, "IMG_Init: %s\n", IMG_GetError());
        SDL_Quit();
        return 1;
    }
    if (TTF_Init() != 0) {
        fprintf(stderr, "TTF_Init: %s\n", TTF_GetError());
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1"); /* logo lissé */

    SDL_Window *win = SDL_CreateWindow("Pac-Man", SDL_WINDOWPOS_CENTERED,
                                       SDL_WINDOWPOS_CENTERED, WIN_W, WIN_H, 0);
    SDL_Renderer *ren = SDL_CreateRenderer(win, -1,
                          SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!win || !ren) {
        fprintf(stderr, "Fenêtre/renderer: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Texture *logo = IMG_LoadTexture(ren, "logo.png");
    Fonts fonts = { charger_police(52), charger_police(32), charger_police(24) };
    if (!logo || !fonts.titre || !fonts.bouton || !fonts.texte) {
        fprintf(stderr, "Chargement logo/police impossible: %s %s\n",
                IMG_GetError(), TTF_GetError());
        return 1;
    }

    Action a = menu_principal(ren, logo, &fonts);
    if (a == ACTION_JOUER) {
        printf("-> Lancer le jeu ici (ex: lancer_jeu(win, ren);)\n");
    }

    TTF_CloseFont(fonts.titre);
    TTF_CloseFont(fonts.bouton);
    TTF_CloseFont(fonts.texte);
    SDL_DestroyTexture(logo);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return 0;
}
#endif