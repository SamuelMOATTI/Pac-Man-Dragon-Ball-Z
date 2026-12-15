#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

#include <stdio.h>
#include <stdbool.h>

#include "menu.h"
#include "map.h"

#define WIDTH 1640
#define HEIGHT 940

#define MENU_W 1640
#define MENU_H 940

#define SPEED 5


/* ---------- Gestion de la fenêtre ---------- */

static void changer_taille(SDL_Window* window, int w, int h)
{
    SDL_SetWindowSize(window, w, h);

    SDL_SetWindowPosition(
            window,
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED
    );
}


/* ---------- Collisions et deplacement ---------- */

/* Colonnes de goku.png */
enum { BAS = 0, HAUT = 1, GAUCHE = 2, DROITE = 3 };

static const int DX[4] = {0, 0, -1, 1};
static const int DY[4] = {1, -1, 0, 0};

static SDL_Texture* texGoku = NULL;

/* Vrai si un des 4 coins du joueur est dans un mur */
static bool touche_mur(const SDL_Rect* r)
{
    int gauche = (r->x - DECAL_X) / TUILE;
    int droite = (r->x + r->w - 1 - DECAL_X) / TUILE;
    int haut   = (r->y - DECAL_Y) / TUILE;
    int bas    = (r->y + r->h - 1 - DECAL_Y) / TUILE;

    return estMur(gauche, haut) || estMur(droite, haut) ||
           estMur(gauche, bas)  || estMur(droite, bas);
}

static bool libre(const SDL_Rect* r, int dir)
{
    SDL_Rect suivant = *r;
    suivant.x += DX[dir];
    suivant.y += DY[dir];
    return !touche_mur(&suivant);
}

/*
 * Avance pixel par pixel. On ne tourne que lorsqu'on est aligne
 * sur une case (le demi-tour est toujours permis).
 * Retourne true si Goku a bouge.
 */
static bool deplacer(SDL_Rect* r, int* dir, int voulue)
{
    bool bouge = false;

    for (int i = 0; i < SPEED; i++)
    {
        bool aligne = (r->x - DECAL_X) % TUILE == 0 &&
                      (r->y - DECAL_Y) % TUILE == 0;
        bool demiTour = DX[voulue] == -DX[*dir] && DY[voulue] == -DY[*dir];

        if (demiTour || (aligne && libre(r, voulue)))
            *dir = voulue;

        if (!libre(r, *dir))
            break;

        r->x += DX[*dir];
        r->y += DY[*dir];
        bouge = true;
    }

    return bouge;
}


/* ---------- Partie de jeu ---------- */

/*
 * Retourne :
 * true  = retour au menu (ECHAP)
 * false = fermeture du jeu
 */

static bool jouer(SDL_Renderer* renderer)
{
    /* Depart : colonne 9, ligne 7. Goku fait la taille d'une case */
    SDL_Rect player = {DECAL_X + 9 * TUILE, DECAL_Y + 7 * TUILE, TUILE, TUILE};

    int direction = BAS;
    int voulue = BAS;
    int compteur = 0;

    SDL_Event event;

    reinitialiserDragonBalls();
    reinitialiserPastilles();

    while (true)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                return false;

            if (event.type == SDL_KEYDOWN &&
                event.key.keysym.sym == SDLK_ESCAPE)
                return true;
        }

        const Uint8* keys = SDL_GetKeyboardState(NULL);
        bool appui = true;

        if (keys[SDL_SCANCODE_UP] || keys[SDL_SCANCODE_W])
            voulue = HAUT;
        else if (keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_S])
            voulue = BAS;
        else if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A])
            voulue = GAUCHE;
        else if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D])
            voulue = DROITE;
        else
            appui = false;

        bool bouge = appui && deplacer(&player, &direction, voulue);

        /* Animation : la bouche change toutes les 8 images */
        compteur = bouge ? compteur + 1 : 0;
        int bouche = (compteur / 8) % 2;   /* 0 = fermee, 1 = ouverte */

        mangerPastille(&player);

        if (mangerDragonBall(&player))
        {
            /* Plus tard : rendre les fantomes vulnerables ici */
        }

        /* Affichage */

        SDL_SetRenderDrawColor(renderer, 15, 15, 30, 255);
        SDL_RenderClear(renderer);

        dessinerMap(renderer);

        SDL_Rect source = {direction * 128, bouche * 128, 128, 128};
        if (texGoku)
            SDL_RenderCopy(renderer, texGoku, &source, &player);
        else
        {   /* image absente : carre de remplacement */
            SDL_SetRenderDrawColor(renderer, 255, 220, 0, 255);
            SDL_RenderFillRect(renderer, &player);
        }

        SDL_RenderPresent(renderer);
    }
}


/* ---------- Programme principal ---------- */

int main(int argc, char* argv[])
{
    (void)argc;
    (void)argv;

    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Erreur SDL : %s\n", SDL_GetError());
        return 1;
    }

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG))
    {
        printf("Erreur SDL_image : %s\n", IMG_GetError());
        SDL_Quit();
        return 1;
    }

    if (TTF_Init() != 0)
    {
        printf("Erreur SDL_ttf : %s\n", TTF_GetError());
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
            "Pac-Man Dragon Ball Z",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            MENU_W,
            MENU_H,
            SDL_WINDOW_SHOWN
    );

    if (window == NULL)
    {
        printf("Erreur fenetre : %s\n", SDL_GetError());
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
            window,
            -1,
            SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (renderer == NULL)
    {
        printf("Erreur renderer : %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");   /* images lissees */
    chargerDragonBalls(renderer);

    texGoku = chargerImage(renderer, "goku.png");

    /* Boucle menu <-> jeu */

    bool running = true;

    while (running)
    {
        changer_taille(window, MENU_W, MENU_H);

        Action choix = menu_lancer(renderer);

        if (choix == ACTION_JOUER)
        {
            changer_taille(window, WIDTH, HEIGHT);
            running = jouer(renderer);
        }
        else
        {
            running = false;
        }
    }

    SDL_DestroyTexture(texGoku);
    libererDragonBalls();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}