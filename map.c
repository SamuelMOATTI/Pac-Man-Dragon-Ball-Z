#include "map.h"

/* Renvoie 1 si la case est un mur : sert au dessin et aux collisions */
int estMur(int x, int y)
{
    /* Hors de la map */
    if (x < 0 || x >= LARGEUR || y < 0 || y >= HAUTEUR)
        return 1;

    /* Bordures */
    if (x == 0 || x == LARGEUR - 1 || y == 0 || y == HAUTEUR - 1)
        return 1;

    /* Murs interieurs, ligne par ligne */
    if (y == 1 &&
        (x == 9))
        return 1;

    if (y == 2 &&
        ((x >= 2 && x <= 3) || (x >= 5 && x <= 7) || x == 9 ||
            (x >= 11 && x <= 13) || (x >= 15 && x <= 16)))
        return 1;

    if (y == 4 &&
        ((x >= 2 && x <= 3) || x == 5 || (x >= 7 && x <= 11) ||
            x == 13 || (x >= 15 && x <= 16)))
        return 1;

    if (y == 5 &&
        (x == 5 || x == 9 || x == 13))
        return 1;

    if (y == 6 &&
        ((x >= 1 && x <= 3) || (x >= 5 && x <= 7) || x == 9 ||
            (x >= 11 && x <= 13) || (x >= 15 && x <= 17)))
        return 1;

    if (y == 8 &&
        ((x >= 2 && x <= 3) || x == 5 || (x >= 7 && x <= 8) ||
            (x >= 10 && x <= 11) || x == 13 || (x >= 15 && x <= 16)))
        return 1;

    if (y == 9 &&
        (x == 5 || x == 7 || x == 11 ||
            x == 13))
        return 1;

    if (y == 10 &&
        ((x >= 2 && x <= 3) || x == 5 || (x >= 7 && x <= 11) ||
            x == 13 || (x >= 15 && x <= 16)))
        return 1;

    if (y == 11 &&
        (x == 9))
        return 1;

    if (y == 12 &&
        ((x >= 2 && x <= 3) || (x >= 5 && x <= 7) || x == 9 ||
            (x >= 11 && x <= 13) || (x >= 15 && x <= 16)))
        return 1;

    if (y == 13 &&
        (x == 3 || x == 15))
        return 1;

    if (y == 14 &&
        (x == 1 || x == 3 || x == 5 ||
            (x >= 7 && x <= 11) || x == 13 || x == 15 ||
            x == 17))
        return 1;

    if (y == 15 &&
        (x == 5 || x == 9 || x == 13))
        return 1;

    if (y == 16 &&
        ((x >= 2 && x <= 7) || x == 9 || (x >= 11 && x <= 16)))
        return 1;

    return 0;
}

/* Cases sans mur et sans pastille (centre de la map) */
static int estVide(int x, int y)
{
    if (x == 9 && (y == 7 || y == 8))
        return 1;
    if (y == 9 && x >= 8 && x <= 10)
        return 1;
    return 0;
}

void dessinerMap(SDL_Renderer *rendu)
{
    for (int y = 0; y < HAUTEUR; y++) {
        for (int x = 0; x < LARGEUR; x++) {
            SDL_Rect caseMap = { DECAL_X + x * TUILE, DECAL_Y + y * TUILE,
                                 TUILE, TUILE };

            if (estMur(x, y)) {
                SDL_SetRenderDrawColor(rendu, 33, 33, 222, 255);
                SDL_RenderFillRect(rendu, &caseMap);
            } else if (!estVide(x, y)) {
                SDL_Rect pastille = { caseMap.x + TUILE / 2 - 2,
                                      caseMap.y + TUILE / 2 - 2, 4, 4 };
                SDL_SetRenderDrawColor(rendu, 255, 200, 150, 255);
                SDL_RenderFillRect(rendu, &pastille);
            }
        }
    }
}