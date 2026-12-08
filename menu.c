
#include "menu.h"

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

#include <stdio.h>
#include <stddef.h>

#define WIN_W   1640
#define WIN_H   940

#define BTN_W   520
#define BTN_H   90
#define BTN_GAP 20


/* ---------- Structures ---------- */

typedef struct
{
    SDL_Rect rect;
    const char *label;
    Action action;

} Button;


typedef struct
{
    TTF_Font *titre;
    TTF_Font *bouton;
    TTF_Font *texte;

} Fonts;


/* ---------- Couleurs ---------- */

static const SDL_Color BLANC = {255, 255, 255, 255};
static const SDL_Color OR = {255, 200, 0, 255};
static const SDL_Color SOMBRE = {20, 20, 40, 255};


/* ---------- Chargement des polices ---------- */

static TTF_Font *charger_police(const char *nom, int taille)
{
    char chemin[1024];

    char *base = SDL_GetBasePath();

    if (!base)
    {
        fprintf(stderr,
                "Impossible de trouver le chemin du programme.\n");

        return NULL;
    }

    snprintf(
        chemin,
        sizeof(chemin),
        "%sassets/%s",
        base,
        nom
    );

    SDL_free(base);

    TTF_Font *font = TTF_OpenFont(chemin, taille);

    if (!font)
    {
        fprintf(
            stderr,
            "Erreur chargement police %s : %s\n",
            chemin,
            TTF_GetError()
        );
    }

    return font;
}


/* ---------- Dessiner du texte ---------- */

/*
 * Si centre != 0 :
 * x et y representent le centre du texte.
 */

static void dessiner_texte(
    SDL_Renderer *r,
    TTF_Font *font,
    const char *txt,
    SDL_Color c,
    int x,
    int y,
    int centre
)
{
    if (!font)
        return;

    SDL_Surface *s = TTF_RenderUTF8_Blended(font, txt, c);

    if (!s)
        return;

    SDL_Texture *t = SDL_CreateTextureFromSurface(r, s);

    if (!t)
    {
        SDL_FreeSurface(s);
        return;
    }

    SDL_Rect dst = {x, y, s->w, s->h};

    if (centre)
    {
        dst.x = x - s->w / 2;
        dst.y = y - s->h / 2;
    }

    SDL_RenderCopy(r, t, NULL, &dst);

    SDL_DestroyTexture(t);
    SDL_FreeSurface(s);
}


/* ---------- Detection de la souris ---------- */

static int point_dans_rect(int x, int y, const SDL_Rect *r)
{
    return (
        x >= r->x &&
        x < r->x + r->w &&
        y >= r->y &&
        y < r->y + r->h
    );
}


/* ---------- Dessiner le fond ---------- */

static void dessiner_fond(SDL_Renderer *r)
{
    SDL_SetRenderDrawColor(r, 13, 22, 48, 255);

    SDL_RenderClear(r);
}


/* ---------- Dessiner les boutons ---------- */

static void dessiner_bouton(
    SDL_Renderer *r,
    Fonts *f,
    const Button *b,
    int selectionne
)
{
    // Bordure doree

    SDL_SetRenderDrawColor(
        r,
        OR.r,
        OR.g,
        OR.b,
        255
    );

    SDL_RenderFillRect(r, &b->rect);

    // Interieur du bouton

    SDL_Rect in = {
        b->rect.x + 3,
        b->rect.y + 3,
        b->rect.w - 6,
        b->rect.h - 6
    };

    if (selectionne)
    {
        SDL_SetRenderDrawColor(r, 255, 150, 0, 255);
    }
    else
    {
        SDL_SetRenderDrawColor(r, 25, 35, 75, 255);
    }

    SDL_RenderFillRect(r, &in);

    // Texte du bouton

    dessiner_texte(
        r,
        f->bouton,
        b->label,
        selectionne ? SOMBRE : BLANC,
        b->rect.x + b->rect.w / 2,
        b->rect.y + b->rect.h / 2,
        1
    );
}


/* ---------- Ecran des regles ---------- */

/*
 * Retourne :
 * 1 = revenir au menu
 * 0 = fermer le programme
 */

static int ecran_regles(SDL_Renderer *r, Fonts *f)
{
    const char *lignes[] =
    {
        "Fleches ou ZQSD : deplacer Son Goku",
        "Mange toutes les pac-gommes pour finir le niveau.",
        "Les super pac-gommes (Dragon Ball) rendent les vilains vulnerables.",
        "Evite les vilains : un contact te fait perdre une vie.",
        "Plus tu manges de vilains d'affilee, plus tu marques !",
        "Les vilains sont plus rapides que toi, mais tu peux les semer dans les couloirs.",
        "Les vilains sont Freezer, Cell, Majin buu et Zamatsu.",
        "Echap : retour au menu"
    };

    int nb = (int)(sizeof(lignes) / sizeof(lignes[0]));

    SDL_Rect retour = {
        (WIN_W - BTN_W) / 2,
        WIN_H - 120,
        BTN_W,
        BTN_H
    };

    Button bt = {
        retour,
        "RETOUR",
        ACTION_JOUER
    };

    int survol = 1;

    SDL_Event e;

    while (1)
    {
        /* Gestion des evenements */

        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                return 0;

            if (e.type == SDL_KEYDOWN)
            {
                SDL_Keycode k = e.key.keysym.sym;

                if (
                    k == SDLK_ESCAPE ||
                    k == SDLK_RETURN ||
                    k == SDLK_SPACE
                )
                {
                    return 1;
                }
            }

            if (
                e.type == SDL_MOUSEBUTTONDOWN &&
                e.button.button == SDL_BUTTON_LEFT &&
                point_dans_rect(
                    e.button.x,
                    e.button.y,
                    &retour
                )
            )
            {
                return 1;
            }
        }

        /* Affichage */

        dessiner_fond(r);

        dessiner_texte(
            r,
            f->titre,
            "REGLES DU JEU",
            OR,
            WIN_W / 2,
            90,
            1
        );

        for (int i = 0; i < nb; i++)
        {
            dessiner_texte(
                r,
                f->texte,
                lignes[i],
                BLANC,
                WIN_W / 2,
                200 + i * 55,
                1
            );
        }

        dessiner_bouton(r, f, &bt, survol);

        SDL_RenderPresent(r);

        SDL_Delay(16);
    }
}


/* ---------- Menu principal ---------- */

static Action menu_principal(
    SDL_Renderer *r,
    SDL_Texture *logo,
    Fonts *f
)
{
    int lw, lh;

    SDL_QueryTexture(logo, NULL, NULL, &lw, &lh);

    int dw = 760;
    int dh = dw * lh / lw;

    SDL_Rect logo_rect = {
        (WIN_W - dw) / 2,
        20,
        dw,
        dh
    };

    /* Creation des boutons */

    Button btns[3] =
    {
        {{0}, "JOUER", ACTION_JOUER},
        {{0}, "REGLES", ACTION_REGLES},
        {{0}, "QUITTER", ACTION_QUITTER}
    };

    int y0 = logo_rect.y + dh + 30;

    for (int i = 0; i < 3; i++)
    {
        btns[i].rect.x = (WIN_W - BTN_W) / 2;
        btns[i].rect.y = y0 + i * (BTN_H + BTN_GAP);
        btns[i].rect.w = BTN_W;
        btns[i].rect.h = BTN_H;
    }

    int sel = 0;

    SDL_Event e;

    while (1)
    {
        int activer = -1;

        /* Gestion des evenements */

        while (SDL_PollEvent(&e))
        {
            switch (e.type)
            {
                case SDL_QUIT:

                    return ACTION_QUITTER;


                case SDL_MOUSEMOTION:

                    for (int i = 0; i < 3; i++)
                    {
                        if (
                            point_dans_rect(
                                e.motion.x,
                                e.motion.y,
                                &btns[i].rect
                            )
                        )
                        {
                            sel = i;
                        }
                    }

                    break;


                case SDL_MOUSEBUTTONDOWN:

                    if (e.button.button == SDL_BUTTON_LEFT)
                    {
                        for (int i = 0; i < 3; i++)
                        {
                            if (
                                point_dans_rect(
                                    e.button.x,
                                    e.button.y,
                                    &btns[i].rect
                                )
                            )
                            {
                                activer = i;
                            }
                        }
                    }

                    break;


                case SDL_KEYDOWN:

                    switch (e.key.keysym.sym)
                    {
                        case SDLK_UP:
                        case SDLK_z:

                            sel = (sel + 2) % 3;
                            break;


                        case SDLK_DOWN:
                        case SDLK_s:

                            sel = (sel + 1) % 3;
                            break;


                        case SDLK_RETURN:
                        case SDLK_KP_ENTER:
                        case SDLK_SPACE:

                            activer = sel;
                            break;


                        case SDLK_ESCAPE:

                            return ACTION_QUITTER;
                    }

                    break;
            }
        }


        /* Execution du bouton selectionne */

        if (activer >= 0)
        {
            if (btns[activer].action == ACTION_REGLES)
            {
                if (!ecran_regles(r, f))
                    return ACTION_QUITTER;
            }
            else
            {
                return btns[activer].action;
            }
        }


        /* Affichage du menu */

        dessiner_fond(r);

        SDL_RenderCopy(r, logo, NULL, &logo_rect);

        for (int i = 0; i < 3; i++)
        {
            dessiner_bouton(
                r,
                f,
                &btns[i],
                i == sel
            );
        }

        SDL_RenderPresent(r);

        SDL_Delay(16);
    }
}


/* ---------- Point d'entree du menu ---------- */

Action menu_lancer(SDL_Renderer *ren)
{
    /* Configuration de la resolution logique */

    int old_w, old_h;

    SDL_RenderGetLogicalSize(ren, &old_w, &old_h);

    SDL_RenderSetLogicalSize(ren, WIN_W, WIN_H);

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");


    /* Chargement du logo */

    char chemin_logo[1024];

    char *base = SDL_GetBasePath();

    if (!base)
    {
        fprintf(stderr, "Impossible de trouver le chemin du programme.\n");

        SDL_RenderSetLogicalSize(ren, old_w, old_h);

        return ACTION_QUITTER;
    }

    snprintf(
        chemin_logo,
        sizeof(chemin_logo),
        "%sassets/logo.png",
        base
    );

    SDL_free(base);


    SDL_Texture *logo = IMG_LoadTexture(ren, chemin_logo);


    /* Chargement des polices */

    Fonts fonts =
    {
        charger_police("font_menu.ttf", 52),
        charger_police("font_menu.ttf", 32),
        charger_police("font_menu.ttf", 24)
    };


    /* Execution du menu */

    Action resultat = ACTION_QUITTER;

    if (!logo)
    {
        fprintf(
            stderr,
            "Logo introuvable (%s) : %s\n",
            chemin_logo,
            IMG_GetError()
        );
    }
    else if (!fonts.titre || !fonts.bouton || !fonts.texte)
    {
        fprintf(
            stderr,
            "Impossible de charger toutes les polices.\n"
        );
    }
    else
    {
        resultat = menu_principal(ren, logo, &fonts);
    }


    /* Liberation des ressources */

    if (fonts.titre)
        TTF_CloseFont(fonts.titre);

    if (fonts.bouton)
        TTF_CloseFont(fonts.bouton);

    if (fonts.texte)
        TTF_CloseFont(fonts.texte);

    if (logo)
        SDL_DestroyTexture(logo);


    /* Restauration de la resolution logique */

    SDL_RenderSetLogicalSize(ren, old_w, old_h);

    return resultat;
}
