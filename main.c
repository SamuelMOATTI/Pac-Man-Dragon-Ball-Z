
#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <stdio.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 600
#define SPEED 5

int main(int argc, char* argv[])
{
    SDL_SetMainReady();

    // Initialisation de SDL2
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Erreur SDL : %s\n", SDL_GetError());
        return 1;
    }

    // Création de la fenêtre
    SDL_Window* window = SDL_CreateWindow(
            "Demo SDL2 - Pac-Man Dragon Ball Z",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            WIDTH,
            HEIGHT,
            SDL_WINDOW_SHOWN
    );

    if (window == NULL)
    {
        printf("Erreur fenêtre : %s\n", SDL_GetError());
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
        SDL_Quit();
        return 1;
    }

    // Position initiale du rectangle
    SDL_Rect player = { 375, 275, 50, 50 };

    // Variables
    bool running = true;
    SDL_Event event;

    printf("SDL2 est lance !\n");
    printf("Utilise les fleches directionnelles pour bouger.\n");
    printf("Appuie sur ECHAP pour quitter.\n");

    // Boucle principale
    while (running)
    {
        // Gestion des evenements
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;

            if (event.type == SDL_KEYDOWN)
            {
                if (event.key.keysym.sym == SDLK_ESCAPE)
                    running = false;
            }
        }

        // Gestion du clavier
        const Uint8* keys = SDL_GetKeyboardState(NULL);

        if (keys[SDL_SCANCODE_UP])
            player.y -= SPEED;

        if (keys[SDL_SCANCODE_DOWN])
            player.y += SPEED;

        if (keys[SDL_SCANCODE_LEFT])
            player.x -= SPEED;

        if (keys[SDL_SCANCODE_RIGHT])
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

    // Liberation de la memoire
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
