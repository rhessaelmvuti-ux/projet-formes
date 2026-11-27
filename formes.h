#ifndef FORMES_H
#define FORMES_H

#include <stdio.h>

typedef struct
{
    int x;
    int y;
} Point;

typedef struct
{
    unsigned char R;
    unsigned char G;
    unsigned char B;
} Color;

typedef struct
{
    Color *couleur_fond;
    Color *couleur_contour;
} Style;

typedef struct
{
    Point *left;
    Style *style;
    int hauteur;
} Carre;

typedef struct
{
    Point *center;
    Style *style;
    int rayon;
} Cercle;

typedef struct
{
    Point *debut;
    Point *fin;
    Style *style;
} Ligne;

Carre *creerCarre(Point *left, Style *style, int hauteur);

Cercle *creerCercle(Point *center, Style *style, int rayon);

Ligne *creerLigne(Point *debut, Point *fin, Style *style);

void afficherCarre(const Carre *carre);
void afficherCercle(const Cercle *cercle);
void afficherLigne(const Ligne *ligne);

void ecrireCarreSVG(FILE *fichier, const Carre *carre);
void ecrireCercleSVG(FILE *fichier, const Cercle *cercle);
void ecrireLigneSVG(FILE *fichier, const Ligne *ligne);
#endif

