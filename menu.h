
#ifndef MENU_H
#define MENU_H

#include <SDL.h>

/* Actions possibles du menu */

typedef enum
{
    ACTION_JOUER,
    ACTION_REGLES,
    ACTION_QUITTER

} Action;


/*
 * Affiche le menu principal.
 *
 * Retourne :
 * ACTION_JOUER    : lancer le jeu
 * ACTION_QUITTER  : fermer le programme
 *
 * ACTION_REGLES est gere directement dans menu.c.
 *
 * SDL, SDL_image et SDL_ttf doivent deja etre initialises.
 */

Action menu_lancer(SDL_Renderer *ren);

#endif
