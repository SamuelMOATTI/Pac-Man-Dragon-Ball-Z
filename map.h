#ifndef MAP_H
#define MAP_H

#include <SDL.h>
#include <SDL_image.h>

#define TUILE    49
#define LARGEUR  19
#define HAUTEUR  19

/* Decalage pour centrer la map dans la fenetre 1640x940 */
#define DECAL_X  ((1640 - LARGEUR * TUILE) / 2)
#define DECAL_Y  ((940 - HAUTEUR * TUILE) / 2)

int estMur(int colonne, int ligne);
void dessinerMap(SDL_Renderer *rendu);

/* Charge une image situee a cote de l'executable (ou du dossier courant) */
SDL_Texture *chargerImage(SDL_Renderer *rendu, const char *nom);

/* Super pac-gums (Dragon Balls) */
void chargerDragonBalls(SDL_Renderer *rendu);
void libererDragonBalls(void);
void reinitialiserDragonBalls(void);
int mangerDragonBall(const SDL_Rect *joueur);

/* Pac-gums classiques */
void reinitialiserPastilles(void);
void mangerPastille(const SDL_Rect *joueur);

#endif