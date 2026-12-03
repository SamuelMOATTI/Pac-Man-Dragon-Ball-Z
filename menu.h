#ifndef MENU_H
#define MENU_H

#include <SDL.h>

typedef enum {
    ACTION_JOUER,
    ACTION_REGLES,   /* géré en interne par le menu, jamais renvoyé */
    ACTION_QUITTER
} Action;

/* Affiche le menu et attend le choix du joueur.
 * Renvoie ACTION_JOUER ou ACTION_QUITTER (croix de la fenêtre / Échap).
 * SDL, SDL_image et SDL_ttf doivent déjà être initialisés. */
Action menu_lancer(SDL_Renderer *ren);

#endif