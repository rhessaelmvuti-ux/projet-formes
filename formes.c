#include "formes.h"
#include <stdlib.h>
#include <stdio.h>

Carre *creerCarre(Point *left, Style *style, int hauteur)
{
    Carre *carre = malloc(sizeof *carre);
    if (carre == NULL)
        return NULL;

    carre->left = left;
    carre->style = style;
    carre->hauteur = hauteur;

    return carre;
}

Cercle *creerCercle(Point *center, Style *style, int rayon)
{
    Cercle *cercle = malloc(sizeof *cercle);
    if (cercle == NULL)
        return NULL;

    cercle->center = center;
    cercle->style = style;
    cercle->rayon = rayon;

    return cercle;
}

Ligne *creerLigne(Point *debut, Point *fin, Style *style)
{
    Ligne *ligne = malloc(sizeof *ligne);
    if (ligne == NULL)
        return NULL;

    ligne->debut = debut;
    ligne->fin = fin;
    ligne->style = style;

    return ligne;
}

static void afficherCouleur(const char *nom, const Color *couleur)
{
    if (couleur == NULL)
    {
        printf("  %s : indisponible\n", nom);
        return;
    }

    printf("  %s : RGB(%u, %u, %u)\n", nom,
           (unsigned int)couleur->R,
           (unsigned int)couleur->G,
           (unsigned int)couleur->B);
}

static void afficherStyle(const Style *style)
{
    if (style == NULL)
    {
        printf("Style : indisponible\n");
        return;
    }

    afficherCouleur("Couleur de fond", style->couleur_fond);
    afficherCouleur("Couleur de contour", style->couleur_contour);
}

void afficherCarre(const Carre *carre)
{
    if (carre == NULL)
    {
        printf("Carre : indisponible\n");
        return;
    }

    printf("Carre\n");
    if (carre->left != NULL)
        printf("  Position gauche : (%d, %d)\n", carre->left->x, carre->left->y);
    else
        printf("  Position gauche : indisponible\n");
    printf("  Hauteur : %d\n", carre->hauteur);
    afficherStyle(carre->style);
}

void afficherCercle(const Cercle *cercle)
{
    if (cercle == NULL)
    {
        printf("Cercle : indisponible\n");
        return;
    }

    printf("Cercle\n");
    if (cercle->center != NULL)
        printf("  Centre : (%d, %d)\n", cercle->center->x, cercle->center->y);
    else
        printf("  Centre : indisponible\n");
    printf("  Rayon : %d\n", cercle->rayon);
    afficherStyle(cercle->style);
}

void afficherLigne(const Ligne *ligne)
{
    if (ligne == NULL)
    {
        printf("Ligne : indisponible\n");
        return;
    }

    printf("Ligne\n");
    if (ligne->debut != NULL)
        printf("  Debut : (%d, %d)\n", ligne->debut->x, ligne->debut->y);
    else
        printf("  Debut : indisponible\n");
    if (ligne->fin != NULL)
        printf("  Fin : (%d, %d)\n", ligne->fin->x, ligne->fin->y);
    else
        printf("  Fin : indisponible\n");
    afficherStyle(ligne->style);
}
static void ecrireCouleurSVG(FILE *fichier, const Color *couleur)
{
    if (couleur == NULL)
        fprintf(fichier, "none");
    else
        fprintf(fichier, "#%02X%02X%02X",
                (unsigned int)couleur->R,
                (unsigned int)couleur->G,
                (unsigned int)couleur->B);
}

void ecrireCarreSVG(FILE *fichier, const Carre *carre)
{
    if (fichier == NULL || carre == NULL || carre->left == NULL)
        return;

    fprintf(fichier, "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"",
            carre->left->x, carre->left->y, carre->hauteur, carre->hauteur);
    ecrireCouleurSVG(fichier, carre->style != NULL ? carre->style->couleur_fond : NULL);
    fprintf(fichier, "\" stroke=\"");
    ecrireCouleurSVG(fichier, carre->style != NULL ? carre->style->couleur_contour : NULL);
    fprintf(fichier, "\" stroke-width=\"1\" />\n");
}

void ecrireCercleSVG(FILE *fichier, const Cercle *cercle)
{
    if (fichier == NULL || cercle == NULL || cercle->center == NULL)
        return;

    fprintf(fichier, "<circle cx=\"%d\" cy=\"%d\" r=\"%d\" fill=\"",
            cercle->center->x, cercle->center->y, cercle->rayon);
    ecrireCouleurSVG(fichier, cercle->style != NULL ? cercle->style->couleur_fond : NULL);
    fprintf(fichier, "\" stroke=\"");
    ecrireCouleurSVG(fichier, cercle->style != NULL ? cercle->style->couleur_contour : NULL);
    fprintf(fichier, "\" stroke-width=\"1\" />\n");
}

void ecrireLigneSVG(FILE *fichier, const Ligne *ligne)
{
    if (fichier == NULL || ligne == NULL || ligne->debut == NULL || ligne->fin == NULL)
        return;

    fprintf(fichier, "<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"",
            ligne->debut->x, ligne->debut->y, ligne->fin->x, ligne->fin->y);
    ecrireCouleurSVG(fichier, ligne->style != NULL ? ligne->style->couleur_contour : NULL);
    fprintf(fichier, "\" stroke-width=\"2\" />\n");
}