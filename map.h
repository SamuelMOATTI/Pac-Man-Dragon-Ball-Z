#ifndef MAP_H
#define MAP_H

#include <SDL.h>

#define TUILE    49
#define LARGEUR  19
#define HAUTEUR  19

/* Decalage pour centrer la map dans la fenetre 1640x940 */
#define DECAL_X  ((1640 - LARGEUR * TUILE) / 2)
#define DECAL_Y  ((940 - HAUTEUR * TUILE) / 2)

int estMur(int colonne, int ligne);
void dessinerMap(SDL_Renderer *rendu);

#endif