
#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <stdio.h>
#include <stdbool.h>
#include "menu.h"

#define WIDTH 1640
#define HEIGHT 940
#define SPEED 5

#define MENU_W 1640
#define MENU_H 940

/* Redimensionne la fenêtre et la recentre à l'écran */
static void changer_taille(SDL_Window* window, int w, int h)
{
    SDL_SetWindowSize(window, w, h);
    SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
}

/* Partie de jeu.
 * Retourne true pour revenir au menu (ECHAP), false pour tout fermer (croix). */
static bool jouer(SDL_Renderer* renderer)
{
    // Position initiale du rectangle
    SDL_Rect player = { 375, 275, 50, 50 };

    SDL_Event event;

    // Boucle principale du jeu
    while (true)
    {
        // Gestion des evenements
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

        // Gestion du clavier
        const Uint8* keys = SDL_GetKeyboardState(NULL);

// Haut : fleche du haut ou Z
        if (keys[SDL_SCANCODE_UP] || keys[SDL_SCANCODE_W])
            player.y -= SPEED;

// Bas : fleche du bas ou S
        if (keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_S])
            player.y += SPEED;

// Gauche : fleche gauche ou Q
        if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A])
            player.x -= SPEED;

// Droite : fleche droite ou D
        if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D])
            player.x += SPEED;

        // Limites de la fenetre
        if (player.x < 0) player.x = 0;
        if (player.y < 0) player.y = 0;
        if (player.x + player.w > WIDTH)
            player.x = WIDTH - player.w;
        if (player.y + player.h > HEIGHT)
            player.y = HEIGHT - player.h;

        // Fond noir
        SDL_SetRenderDrawColor(renderer, 15, 15, 30, 255);
        SDL_RenderClear(renderer);

        // Rectangle bleu
        SDL_SetRenderDrawColor(renderer, 0, 180, 255, 255);
        SDL_RenderFillRect(renderer, &player);

        // Contour blanc
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &player);

        // Affichage final
        SDL_RenderPresent(renderer);
    }
}

int main(int argc, char* argv[])
{
    (void)argc;
    (void)argv;

    SDL_SetMainReady();

    // Initialisation de SDL2
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Erreur SDL : %s\n", SDL_GetError());
        return 1;
    }

    // Initialisation des extensions (logo PNG + texte du menu)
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

    // Création de la fenêtre (à la taille du menu au départ)
    SDL_Window* window = SDL_CreateWindow(
            "Demo SDL2 - Pac-Man Dragon Ball Z",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            MENU_W,
            MENU_H,
            SDL_WINDOW_SHOWN
    );

    if (window == NULL)
    {
        printf("Erreur fenêtre : %s\n", SDL_GetError());
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    // Création du renderer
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

    // Boucle menu <-> jeu
    bool running = true;
    while (running)
    {
        changer_taille(window, MENU_W, MENU_H);
        Action choix = menu_lancer(renderer);

        if (choix == ACTION_JOUER)
        {
            changer_taille(window, WIDTH, HEIGHT);
            running = jouer(renderer);   // true = retour au menu, false = quitter
        }
        else
        {
            running = false;             // ACTION_QUITTER
        }
    }

    // Liberation de la memoire
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}