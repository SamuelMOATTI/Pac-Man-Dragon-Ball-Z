#define SDL_MAIN_HANDLED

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
#define TAILLE_JOUEUR 39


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


/* ---------- Collisions ---------- */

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

/* Avance pixel par pixel et s'arrete contre le mur */
static void deplacer(SDL_Rect* r, int dx, int dy)
{
    for (int i = 0; i < SPEED; i++)
    {
        SDL_Rect suivant = *r;
        suivant.x += dx;
        suivant.y += dy;

        if (touche_mur(&suivant))
            return;

        *r = suivant;
    }
}


/* ---------- Partie de jeu ---------- */

/*
 * Retourne :
 * true  = retour au menu (ECHAP)
 * false = fermeture du jeu
 */

static bool jouer(SDL_Renderer* renderer)
{
    /* Depart : colonne 9, ligne 7 */
    SDL_Rect player = {
        DECAL_X + 9 * TUILE + (TUILE - TAILLE_JOUEUR) / 2,
        DECAL_Y + 7 * TUILE + (TUILE - TAILLE_JOUEUR) / 2,
        TAILLE_JOUEUR,
        TAILLE_JOUEUR
    };

    SDL_Event event;

    reinitialiserDragonBalls();

    while (true)
    {
        /* Gestion des evenements */

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                return false;

            if (event.type == SDL_KEYDOWN)
            {
                if (event.key.keysym.sym == SDLK_ESCAPE)
                    return true;
            }
        }

        /* Gestion du clavier */

        const Uint8* keys = SDL_GetKeyboardState(NULL);

        // Haut : fleche du haut ou Z
        if (keys[SDL_SCANCODE_UP] || keys[SDL_SCANCODE_W])
            deplacer(&player, 0, -1);

        // Bas : fleche du bas ou S
        if (keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_S])
            deplacer(&player, 0, 1);

        // Gauche : fleche gauche ou Q
        if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A])
            deplacer(&player, -1, 0);

        // Droite : fleche droite ou D
        if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D])
            deplacer(&player, 1, 0);

        if (mangerDragonBall(&player))
        {
            /* Plus tard : rendre les fantomes vulnerables ici */
        }

        /* Affichage */

        SDL_SetRenderDrawColor(renderer, 15, 15, 30, 255);
        SDL_RenderClear(renderer);

        dessinerMap(renderer);

        // Rectangle du joueur
        SDL_SetRenderDrawColor(renderer, 0, 180, 255, 255);
        SDL_RenderFillRect(renderer, &player);

        // Contour blanc
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &player);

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

    chargerDragonBalls(renderer);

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

    libererDragonBalls();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}