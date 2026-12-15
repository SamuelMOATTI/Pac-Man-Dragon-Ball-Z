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

int estMaisonFantomes(int x, int y)
{
    return x >= MAISON_X1 && x <= MAISON_X2 &&
           y >= MAISON_Y1 && y <= MAISON_Y2;
}

int estMurPourJoueur(int x, int y)
{
    return estMur(x, y) || estMaisonFantomes(x, y);
}

/* Cases sans mur et sans pastille */
static int estVide(int x, int y)
{
    if (x == 9 && y == 8)                     /* entree de la maison */
        return 1;
    if (x == DEPART_COL && y == DEPART_LIGNE) /* depart de Goku */
        return 1;
    if (y == 9 && x >= 8 && x <= 10)
        return 1;
    return 0;
}

/* ---------- Chargement des fichiers (dossier assets) ---------- */

/* Cherche assets/<nom> a cote de l'executable, puis dans les dossiers
   parents (IDE qui met l'executable dans build/ ou cmake-build-debug/),
   puis dans le dossier courant. Le nom sans dossier est essaye en dernier. */
int trouverChemin(const char *nom, char *chemin, size_t taille)
{
    const char *montees[]  = { "", "../", "../../", "../../../" };
    const char *dossiers[] = { "assets/", "" };
    char *base = SDL_GetBasePath();
    int trouve = 0;

    for (int pass = 0; pass < 2 && !trouve; pass++) {
        if (pass == 0 && !base)
            continue;

        for (int i = 0; i < 4 && !trouve; i++) {
            for (int d = 0; d < 2 && !trouve; d++) {
                SDL_snprintf(chemin, taille, "%s%s%s%s",
                             pass == 0 ? base : "", montees[i],
                             dossiers[d], nom);

                SDL_RWops *f = SDL_RWFromFile(chemin, "rb");   /* existe ? */
                if (f) {
                    SDL_RWclose(f);
                    trouve = 1;
                }
            }
        }
    }

    SDL_free(base);
    return trouve;
}

SDL_Texture *chargerImage(SDL_Renderer *rendu, const char *nom)
{
    char chemin[1024];
    SDL_Texture *tex = NULL;

    if (trouverChemin(nom, chemin, sizeof(chemin)))
        tex = IMG_LoadTexture(rendu, chemin);

    if (!tex)
        SDL_Log("Impossible de charger %s : %s", nom, IMG_GetError());

    return tex;
}

SDL_Surface *chargerSurface(const char *nom)
{
    char chemin[1024];
    SDL_Surface *surf = NULL;

    if (trouverChemin(nom, chemin, sizeof(chemin)))
        surf = IMG_Load(chemin);

    if (!surf)
        SDL_Log("Impossible de charger %s : %s", nom, IMG_GetError());

    return surf;
}

/* ---------- Dragon Balls ---------- */

/* Positions des 4 boules : les 4 coins (colonne, ligne) */
static const int ballX[4] = { 1, 17,  1, 17 };
static const int ballY[4] = { 1,  1, 17, 17 };
static int ballPresente[4] = { 1, 1, 1, 1 };
static SDL_Texture *texBalls = NULL;

void chargerDragonBalls(SDL_Renderer *rendu)
{
    texBalls = chargerImage(rendu, "dragonballs.png");
}

void libererDragonBalls(void)
{
    SDL_DestroyTexture(texBalls);
}

void reinitialiserDragonBalls(void)
{
    for (int i = 0; i < 4; i++)
        ballPresente[i] = 1;
}

/* Renvoie 1 si le joueur vient de manger une boule */
int mangerDragonBall(const SDL_Rect *joueur)
{
    int colonne = (joueur->x + joueur->w / 2 - DECAL_X) / TUILE;
    int ligne   = (joueur->y + joueur->h / 2 - DECAL_Y) / TUILE;

    for (int i = 0; i < 4; i++) {
        if (ballPresente[i] && colonne == ballX[i] && ligne == ballY[i]) {
            ballPresente[i] = 0;
            return 1;
        }
    }
    return 0;
}

static int aUneBall(int x, int y)
{
    for (int i = 0; i < 4; i++)
        if (x == ballX[i] && y == ballY[i])
            return 1;
    return 0;
}

/* ---------- Pac-gums classiques ---------- */

/* 1 = la pastille de cette case a ete mangee */
static int mangee[HAUTEUR][LARGEUR];

void reinitialiserPastilles(void)
{
    SDL_memset(mangee, 0, sizeof(mangee));
}

/* Renvoie 1 si le joueur vient de manger une pastille */
int mangerPastille(const SDL_Rect *joueur)
{
    /* Case sous le centre du joueur */
    int colonne = (joueur->x + joueur->w / 2 - DECAL_X) / TUILE;
    int ligne   = (joueur->y + joueur->h / 2 - DECAL_Y) / TUILE;

    if (estMur(colonne, ligne) || estVide(colonne, ligne) ||
        aUneBall(colonne, ligne) || mangee[ligne][colonne])
        return 0;

    mangee[ligne][colonne] = 1;
    return 1;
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
            } else if (!estVide(x, y) && !aUneBall(x, y) && !mangee[y][x]) {
                SDL_Rect pastille = { caseMap.x + TUILE / 2 - 2,
                                      caseMap.y + TUILE / 2 - 2, 4, 4 };
                SDL_SetRenderDrawColor(rendu, 255, 200, 150, 255);
                SDL_RenderFillRect(rendu, &pastille);
            }
        }
    }

    /* Les Dragon Balls (1 a 4 etoiles) */
    for (int i = 0; i < 4; i++) {
        if (!ballPresente[i])
            continue;

        SDL_Rect source = { i * 128, 0, 128, 128 };
        SDL_Rect dest = { DECAL_X + ballX[i] * TUILE + 6,
                          DECAL_Y + ballY[i] * TUILE + 6,
                          TUILE - 12, TUILE - 12 };
        if (texBalls)
            SDL_RenderCopy(rendu, texBalls, &source, &dest);
        else {   /* image absente : rond de remplacement */
            SDL_SetRenderDrawColor(rendu, 255, 160, 0, 255);
            SDL_RenderFillRect(rendu, &dest);
        }
    }
}