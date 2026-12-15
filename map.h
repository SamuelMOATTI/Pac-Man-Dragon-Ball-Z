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

/* Case de depart de Goku (colonne, ligne) */
#define DEPART_COL 9
#define DEPART_LIGNE 13

/* Maison des fantomes : colonnes 7 a 11, lignes 8 a 10 */
#define MAISON_X1 7
#define MAISON_X2 11
#define MAISON_Y1 8
#define MAISON_Y2 10

int estMur(int colonne, int ligne);

/* Vrai si la case est dans la maison des fantomes */
int estMaisonFantomes(int colonne, int ligne);

/* Mur pour Goku : murs + maison des fantomes (interdite).
   Les fantomes utiliseront estMur() : ils peuvent sortir de la maison. */
int estMurPourJoueur(int colonne, int ligne);
void dessinerMap(SDL_Renderer *rendu);

/* Cherche assets/<nom> a cote de l'executable, dans les dossiers parents,
   puis dans le dossier courant. Renvoie 1 si le fichier existe. */
int trouverChemin(const char *nom, char *chemin, size_t taille);

/* Charge une image du dossier assets (texture ou surface) */
SDL_Texture *chargerImage(SDL_Renderer *rendu, const char *nom);
SDL_Surface *chargerSurface(const char *nom);

/* Super pac-gums (Dragon Balls) */
void chargerDragonBalls(SDL_Renderer *rendu);
void libererDragonBalls(void);
void reinitialiserDragonBalls(void);
int mangerDragonBall(const SDL_Rect *joueur);

/* Pac-gums classiques */
void reinitialiserPastilles(void);
int mangerPastille(const SDL_Rect *joueur);

#endif