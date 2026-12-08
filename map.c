#include "map.h"

/* '#' = mur, '.' = pastille, ' ' = vide */
const char map[HAUTEUR][LARGEUR + 1] = {
    "###################",
    "#........#........#",
    "#.##.###.#.###.##.#",
    "#.................#",
    "#.##.#.#####.#.##.#",
    "#....#...#...#....#",
    "####.###.#.###.####",
    "#........ ........#",
    "#.##.#.## ##.#.##.#",
    "#....#.#   #.#....#",
    "#.##.#.#####.#.##.#",
    "#........#........#",
    "#.##.###.#.###.##.#",
    "#..#...........#..#",
    "##.#.#.#####.#.#.##",
    "#....#...#...#....#",
    "#.######.#.######.#",
    "#.................#",
    "###################"
};

/* Renvoie 1 si la case est un mur (ou hors de la map) : sert aux collisions */
int estMur(int colonne, int ligne)
{
    if (colonne < 0 || colonne >= LARGEUR || ligne < 0 || ligne >= HAUTEUR)
        return 1;
    return map[ligne][colonne] == '#';
}

void dessinerMap(SDL_Renderer *rendu)
{
    for (int y = 0; y < HAUTEUR; y++) {
        for (int x = 0; x < LARGEUR; x++) {
            SDL_Rect caseMap = { DECAL_X + x * TUILE, DECAL_Y + y * TUILE,
                                 TUILE, TUILE };

            if (map[y][x] == '#') {
                SDL_SetRenderDrawColor(rendu, 33, 33, 222, 255);
                SDL_RenderFillRect(rendu, &caseMap);
            } else if (map[y][x] == '.') {
                SDL_Rect pastille = { caseMap.x + TUILE / 2 - 2,
                                      caseMap.y + TUILE / 2 - 2, 4, 4 };
                SDL_SetRenderDrawColor(rendu, 255, 200, 150, 255);
                SDL_RenderFillRect(rendu, &pastille);
            }
        }
    }
}