#define SDL_MAIN_HANDLED

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

#include <stdio.h>
#include <stdbool.h>

#include "menu.h"
#include "map.h"

#define WIDTH 1640
#define HEIGHT 940

#define MENU_W 1640
#define MENU_H 940

#define SPEED 5
#define PAS_MS (1000.0 / 60.0)   /* une mise a jour = 1/60 s */


/* ---------- Gestion de la fenêtre ---------- */

static void changer_taille(SDL_Window* window, int w, int h)
{
    /* En plein ecran on ne touche pas a la fenetre */
    if (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN)
        return;

    /* Reduit la fenetre si elle depasse de l'ecran (petits portables) */
    SDL_Rect zone;
    if (SDL_GetDisplayUsableBounds(SDL_GetWindowDisplayIndex(window), &zone) == 0)
    {
        double kx = (zone.w - 40) / (double)w;
        double ky = (zone.h - 80) / (double)h;
        double k = kx < ky ? kx : ky;

        if (k < 1.0)
        {
            w = (int)(w * k);
            h = (int)(h * k);
        }
    }

    SDL_SetWindowSize(window, w, h);

    SDL_SetWindowPosition(
        window,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED
    );
}


/* F11 (ou Alt+Entree) : plein ecran, dans le menu comme dans le jeu */
static int touche_plein_ecran(void* donnee, SDL_Event* e)
{
    if (e->type == SDL_KEYDOWN && !e->key.repeat &&
        (e->key.keysym.sym == SDLK_F11 ||
         (e->key.keysym.sym == SDLK_RETURN && (e->key.keysym.mod & KMOD_ALT))))
    {
        SDL_Window* window = (SDL_Window*)donnee;
        Uint32 flags = SDL_GetWindowFlags(window);

        SDL_SetWindowFullscreen(window,
            (flags & SDL_WINDOW_FULLSCREEN) ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);
    }
    return 0;
}


/* ---------- Collisions et deplacement ---------- */

/* Colonnes de goku.png */
enum { BAS = 0, HAUT = 1, GAUCHE = 2, DROITE = 3 };

static const int DX[4] = {0, 0, -1, 1};
static const int DY[4] = {1, -1, 0, 0};

static SDL_Texture* texGoku = NULL;

/* ---------- Score ---------- */

static TTF_Font* fontScore = NULL;

static void dessiner_score(SDL_Renderer* renderer, int score)
{
    if (!fontScore)
        return;

    char texte[32];
    snprintf(texte, sizeof(texte), "SCORE : %d", score);

    SDL_Color couleur = {255, 200, 0, 255};
    SDL_Surface* s = TTF_RenderUTF8_Blended(fontScore, texte, couleur);
    if (!s)
        return;

    SDL_Texture* t = SDL_CreateTextureFromSurface(renderer, s);
    if (t)
    {
        /* Centre dans la marge du haut, au-dessus de la map */
        SDL_Rect dst = {DECAL_X, (DECAL_Y - s->h) / 2, s->w, s->h};
        SDL_RenderCopy(renderer, t, NULL, &dst);
        SDL_DestroyTexture(t);
    }

    SDL_FreeSurface(s);
}

/* Vrai si un des 4 coins du joueur est dans un mur */
static bool touche_mur(const SDL_Rect* r)
{
    int gauche = (r->x - DECAL_X) / TUILE;
    int droite = (r->x + r->w - 1 - DECAL_X) / TUILE;
    int haut   = (r->y - DECAL_Y) / TUILE;
    int bas    = (r->y + r->h - 1 - DECAL_Y) / TUILE;

    return estMurPourJoueur(gauche, haut) || estMurPourJoueur(droite, haut) ||
           estMurPourJoueur(gauche, bas)  || estMurPourJoueur(droite, bas);
}

static bool libre(const SDL_Rect* r, int dir)
{
    SDL_Rect suivant = *r;
    suivant.x += DX[dir];
    suivant.y += DY[dir];
    return !touche_mur(&suivant);
}

/*
 * Avance pixel par pixel. On ne tourne que lorsqu'on est aligne
 * sur une case (le demi-tour est toujours permis).
 * Retourne true si Goku a bouge.
 */
static bool deplacer(SDL_Rect* r, int* dir, int voulue)
{
    bool bouge = false;

    for (int i = 0; i < SPEED; i++)
    {
        bool aligne = (r->x - DECAL_X) % TUILE == 0 &&
                      (r->y - DECAL_Y) % TUILE == 0;
        bool demiTour = DX[voulue] == -DX[*dir] && DY[voulue] == -DY[*dir];

        if (demiTour || (aligne && libre(r, voulue)))
            *dir = voulue;

        if (!libre(r, *dir))
            break;

        r->x += DX[*dir];
        r->y += DY[*dir];
        bouge = true;
    }

    return bouge;
}


/* ---------- Partie de jeu ---------- */

/*
 * Retourne :
 * true  = retour au menu (ECHAP)
 * false = fermeture du jeu
 */

static bool jouer(SDL_Renderer* renderer)
{
    /* Goku fait la taille d'une case */
    SDL_Rect player = {DECAL_X + DEPART_COL * TUILE,
                       DECAL_Y + DEPART_LIGNE * TUILE, TUILE, TUILE};

    int direction = BAS;
    int voulue = BAS;
    int score = 0;
    int compteur = 0;
    bool enMarche = false;   /* devient vrai au premier appui */

    double accumulateur = 0;
    Uint32 dernier = SDL_GetTicks();

    SDL_Event event;

    reinitialiserDragonBalls();
    reinitialiserPastilles();

    while (true)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                return false;

            if (event.type == SDL_KEYDOWN &&
                event.key.keysym.sym == SDLK_ESCAPE)
                return true;
        }

        const Uint8* keys = SDL_GetKeyboardState(NULL);

        /* Une touche memorise la direction voulue : Goku tourne des qu'il
           le peut, puis continue tout seul. */
        if (keys[SDL_SCANCODE_UP] || keys[SDL_SCANCODE_W])
        {
            voulue = HAUT;
            enMarche = true;
        }
        else if (keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_S])
        {
            voulue = BAS;
            enMarche = true;
        }
        else if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A])
        {
            voulue = GAUCHE;
            enMarche = true;
        }
        else if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D])
        {
            voulue = DROITE;
            enMarche = true;
        }

        /* Mise a jour a vitesse FIXE (60 fois par seconde), quelle que
           soit la frequence de l'ecran (60, 120, 144 Hz...). */
        Uint32 maintenant = SDL_GetTicks();
        accumulateur += maintenant - dernier;
        dernier = maintenant;

        if (accumulateur > 5 * PAS_MS)      /* evite de rattraper trop de retard */
            accumulateur = 5 * PAS_MS;

        while (accumulateur >= PAS_MS)
        {
            accumulateur -= PAS_MS;

            bool bouge = enMarche && deplacer(&player, &direction, voulue);

            /* Animation : la bouche change toutes les 8 mises a jour */
            compteur = bouge ? compteur + 1 : 0;

            if (mangerPastille(&player))
                score++;

            if (mangerDragonBall(&player))
            {
                /* Plus tard : rendre les fantomes vulnerables ici */
            }
        }

        int bouche = (compteur / 8) % 2;   /* 0 = fermee, 1 = ouverte */

        /* Affichage */

        SDL_SetRenderDrawColor(renderer, 15, 15, 30, 255);
        SDL_RenderClear(renderer);

        dessinerMap(renderer);

        SDL_Rect source = {direction * 128, bouche * 128, 128, 128};
        if (texGoku)
            SDL_RenderCopy(renderer, texGoku, &source, &player);
        else
        {   /* image absente : carre de remplacement */
            SDL_SetRenderDrawColor(renderer, 255, 220, 0, 255);
            SDL_RenderFillRect(renderer, &player);
        }
        dessiner_score(renderer, score);
        SDL_RenderPresent(renderer);
    }
}


/* ---------- Programme principal ---------- */

int main(int argc, char* argv[])
{
    (void)argc;
    (void)argv;

    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Erreur SDL : %s\n", SDL_GetError());
        return 1;
    }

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

    /* Police du score (assets/font_jeu.ttf) */
    char chemin[1024];
    if (trouverChemin("font_jeu.ttf", chemin, sizeof(chemin)))
    {
        fontScore = TTF_OpenFont(chemin, 36);
        if (!fontScore)
            printf("Erreur police score : %s\n", TTF_GetError());
    }
    else
    {
        printf("Police font_jeu.ttf introuvable\n");
    }

    SDL_Window* window = SDL_CreateWindow(
        "Pac-Man Dragon Ball Z",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        MENU_W,
        MENU_H,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );

    if (window == NULL)
    {
        printf("Erreur fenetre : %s\n", SDL_GetError());
        if (fontScore)
            TTF_CloseFont(fontScore);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    /* Icone de la fenetre / barre des taches (assets/icone.png) */
    SDL_Surface* icone = chargerSurface("icone.png");
    if (icone != NULL)
    {
        SDL_SetWindowIcon(window, icone);
        SDL_FreeSurface(icone);
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (renderer == NULL)
    {
        printf("Erreur renderer : %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        if (fontScore)
            TTF_CloseFont(fontScore);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");   /* images lissees */

    /* Le jeu est dessine en 1640x940 puis agrandi/reduit a la fenetre
       (bandes noires si le format est different) */
    SDL_RenderSetLogicalSize(renderer, WIDTH, HEIGHT);
    SDL_AddEventWatch(touche_plein_ecran, window);
    chargerDragonBalls(renderer);

    texGoku = chargerImage(renderer, "goku.png");

    /* Boucle menu <-> jeu */

    bool running = true;

    while (running)
    {
        changer_taille(window, MENU_W, MENU_H);

        Action choix = menu_lancer(renderer);

        if (choix == ACTION_JOUER)
        {
            changer_taille(window, WIDTH, HEIGHT);
            running = jouer(renderer);
        }
        else
        {
            running = false;
        }
    }

    SDL_DelEventWatch(touche_plein_ecran, window);
    SDL_DestroyTexture(texGoku);
    libererDragonBalls();
    if (fontScore)
        TTF_CloseFont(fontScore);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}