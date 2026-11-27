#include <stdio.h>
#include <stdlib.h>
#include "formes.h"

#define MAX_FORMES 100

typedef enum
{
    TYPE_CARRE,
    TYPE_CERCLE,
    TYPE_LIGNE
} TypeForme;

typedef struct
{
    TypeForme type;
    Point points[2];
    union
    {
        Carre *carre;
        Cercle *cercle;
        Ligne *ligne;
    } forme;
} FormeEnMemoire;

/* Les formes gardent leurs coordonnees dans points[]. */
static void reajusterPointeurs(FormeEnMemoire *forme)
{
    if (forme->type == TYPE_CARRE)
        forme->forme.carre->left = &forme->points[0];
    else if (forme->type == TYPE_CERCLE)
        forme->forme.cercle->center = &forme->points[0];
    else
    {
        forme->forme.ligne->debut = &forme->points[0];
        forme->forme.ligne->fin = &forme->points[1];
    }
}

static void afficherToutesLesFormes(const FormeEnMemoire formes[], int nombreFormes)
{
    int i;

    if (nombreFormes == 0)
    {
        printf("Aucune forme n'a encore ete creee.\n");
        return;
    }

    for (i = 0; i < nombreFormes; i++)
    {
        printf("\nForme %d :\n", i + 1);

        if (formes[i].type == TYPE_CARRE)
            afficherCarre(formes[i].forme.carre);
        else if (formes[i].type == TYPE_CERCLE)
            afficherCercle(formes[i].forme.cercle);
        else
            afficherLigne(formes[i].forme.ligne);
    }
}

static void libererUneForme(FormeEnMemoire *forme)
{
    if (forme->type == TYPE_CARRE)
        free(forme->forme.carre);
    else if (forme->type == TYPE_CERCLE)
        free(forme->forme.cercle);
    else
        free(forme->forme.ligne);
}

static void libererToutesLesFormes(FormeEnMemoire formes[], int nombreFormes)
{
    int i;

    for (i = 0; i < nombreFormes; i++)
        libererUneForme(&formes[i]);
}

/* Retourne 1 si une forme a ete creee, 0 si on revient au menu, -1 en cas d'erreur. */
static int creerForme(FormeEnMemoire formes[], int *nombreFormes, Style *style)
{
    int choixForme;
    int x, y, x2, y2, mesure;
    FormeEnMemoire *nouvelleForme;

    if (*nombreFormes == MAX_FORMES)
    {
        printf("La limite de %d formes est atteinte.\n", MAX_FORMES);
        return 0;
    }

    printf("\n--- Creation d'une forme ---\n");
    printf("1. Carre\n");
    printf("2. Cercle\n");
    printf("3. Ligne\n");
    printf("0. Retour au menu principal\n");
    printf("Type de forme : ");

    if (scanf("%d", &choixForme) != 1)
        return -1;
    if (choixForme == 0)
        return 0;
    if (choixForme < 1 || choixForme > 3)
    {
        printf("Choix invalide.\n");
        return 0;
    }

    nouvelleForme = &formes[*nombreFormes];

    if (choixForme == 1)
    {
        printf("Carre : position x y, puis hauteur : ");
        if (scanf("%d %d %d", &x, &y, &mesure) != 3)
            return -1;
        if (mesure <= 0)
        {
            printf("La hauteur doit etre positive.\n");
            return 0;
        }

        nouvelleForme->type = TYPE_CARRE;
        nouvelleForme->points[0].x = x;
        nouvelleForme->points[0].y = y;
        nouvelleForme->forme.carre = creerCarre(&nouvelleForme->points[0], style, mesure);
        if (nouvelleForme->forme.carre == NULL)
            return -1;

        afficherCarre(nouvelleForme->forme.carre);
    }
    else if (choixForme == 2)
    {
        printf("Cercle : centre x y, puis rayon : ");
        if (scanf("%d %d %d", &x, &y, &mesure) != 3)
            return -1;
        if (mesure <= 0)
        {
            printf("Le rayon doit etre positif.\n");
            return 0;
        }

        nouvelleForme->type = TYPE_CERCLE;
        nouvelleForme->points[0].x = x;
        nouvelleForme->points[0].y = y;
        nouvelleForme->forme.cercle = creerCercle(&nouvelleForme->points[0], style, mesure);
        if (nouvelleForme->forme.cercle == NULL)
            return -1;

        afficherCercle(nouvelleForme->forme.cercle);
    }
    else
    {
        printf("Ligne : debut x y, puis fin x y : ");
        if (scanf("%d %d %d %d", &x, &y, &x2, &y2) != 4)
            return -1;

        nouvelleForme->type = TYPE_LIGNE;
        nouvelleForme->points[0].x = x;
        nouvelleForme->points[0].y = y;
        nouvelleForme->points[1].x = x2;
        nouvelleForme->points[1].y = y2;
        nouvelleForme->forme.ligne = creerLigne(&nouvelleForme->points[0],
                                                 &nouvelleForme->points[1], style);
        if (nouvelleForme->forme.ligne == NULL)
            return -1;

        afficherLigne(nouvelleForme->forme.ligne);
    }

    (*nombreFormes)++;
    return 1;
}

/* Retourne 0 si la saisie n'est pas un nombre. */
static int modifierForme(FormeEnMemoire formes[], int nombreFormes)
{
    int numero, x, y, x2, y2, mesure;
    int index;

    if (nombreFormes == 0)
    {
        printf("Aucune forme a modifier.\n");
        return 1;
    }

    printf("Numero de la forme a modifier (1-%d) : ", nombreFormes);
    if (scanf("%d", &numero) != 1)
        return 0;
    if (numero < 1 || numero > nombreFormes)
    {
        printf("Numero invalide.\n");
        return 1;
    }

    index = numero - 1;

    if (formes[index].type == TYPE_CARRE)
    {
        printf("Nouveau carre : position x y, puis hauteur : ");
        if (scanf("%d %d %d", &x, &y, &mesure) != 3)
            return 0;
        if (mesure <= 0)
        {
            printf("La hauteur doit etre positive.\n");
            return 1;
        }

        formes[index].points[0].x = x;
        formes[index].points[0].y = y;
        formes[index].forme.carre->hauteur = mesure;
        afficherCarre(formes[index].forme.carre);
    }
    else if (formes[index].type == TYPE_CERCLE)
    {
        printf("Nouveau cercle : centre x y, puis rayon : ");
        if (scanf("%d %d %d", &x, &y, &mesure) != 3)
            return 0;
        if (mesure <= 0)
        {
            printf("Le rayon doit etre positif.\n");
            return 1;
        }

        formes[index].points[0].x = x;
        formes[index].points[0].y = y;
        formes[index].forme.cercle->rayon = mesure;
        afficherCercle(formes[index].forme.cercle);
    }
    else
    {
        printf("Nouvelle ligne : debut x y, puis fin x y : ");
        if (scanf("%d %d %d %d", &x, &y, &x2, &y2) != 4)
            return 0;

        formes[index].points[0].x = x;
        formes[index].points[0].y = y;
        formes[index].points[1].x = x2;
        formes[index].points[1].y = y2;
        afficherLigne(formes[index].forme.ligne);
    }

    printf("Forme modifiee.\n");
    return 1;
}

/* Retourne 0 si la saisie du numero n'est pas un nombre. */
static int supprimerForme(FormeEnMemoire formes[], int *nombreFormes)
{
    int numero;
    int index;

    if (*nombreFormes == 0)
    {
        printf("Aucune forme a supprimer.\n");
        return 1;
    }

    printf("Numero de la forme a supprimer (1-%d) : ", *nombreFormes);
    if (scanf("%d", &numero) != 1)
        return 0;
    if (numero < 1 || numero > *nombreFormes)
    {
        printf("Numero invalide.\n");
        return 1;
    }

    index = numero - 1;
    libererUneForme(&formes[index]);

    for (; index < *nombreFormes - 1; index++)
    {
        formes[index] = formes[index + 1];
        reajusterPointeurs(&formes[index]);
    }

    (*nombreFormes)--;
    printf("Forme supprimee.\n");
    return 1;
}

static int exporterToutesLesFormesSVG(const FormeEnMemoire formes[], int nombreFormes)
{
    FILE *fichier = fopen("formes.svg", "w");
    int i;

    if (fichier == NULL)
        return 0;

    fprintf(fichier,
            "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"800\" height=\"600\" viewBox=\"0 0 800 600\">\n");

    for (i = 0; i < nombreFormes; i++)
    {
        if (formes[i].type == TYPE_CARRE)
            ecrireCarreSVG(fichier, formes[i].forme.carre);
        else if (formes[i].type == TYPE_CERCLE)
            ecrireCercleSVG(fichier, formes[i].forme.cercle);
        else
            ecrireLigneSVG(fichier, formes[i].forme.ligne);
    }

    fprintf(fichier, "</svg>\n");
    return fclose(fichier) == 0;
}

int main(void)
{
    int choix;
    int resultat;
    int nombreFormes = 0;
    FormeEnMemoire formes[MAX_FORMES];
    Color fond = {220, 220, 255};
    Color contour = {20, 40, 120};
    Style style = {&fond, &contour};

    do
    {
        printf("\n=== Gestion des formes ===\n");
        printf("1. Creer une forme\n");
        printf("2. Afficher toutes les formes\n");
        printf("3. Modifier une forme\n");
        printf("4. Supprimer une forme\n");
        printf("5. Exporter les formes en SVG\n");
        printf("0. Quitter\n");
        printf("Ton choix : ");

        if (scanf("%d", &choix) != 1)
        {
            fprintf(stderr, "Erreur : entre un nombre.\n");
            libererToutesLesFormes(formes, nombreFormes);
            return EXIT_FAILURE;
        }

        switch (choix)
        {
            case 0:
                printf("Fin du programme.\n");
                break;
            case 1:
                resultat = creerForme(formes, &nombreFormes, &style);
                if (resultat < 0)
                {
                    fprintf(stderr, "Erreur de saisie ou de memoire.\n");
                    libererToutesLesFormes(formes, nombreFormes);
                    return EXIT_FAILURE;
                }
                break;
            case 2:
                afficherToutesLesFormes(formes, nombreFormes);
                break;
            case 3:
                if (!modifierForme(formes, nombreFormes))
                {
                    fprintf(stderr, "Erreur de saisie.\n");
                    libererToutesLesFormes(formes, nombreFormes);
                    return EXIT_FAILURE;
                }
                break;
            case 4:
                if (!supprimerForme(formes, &nombreFormes))
                {
                    fprintf(stderr, "Erreur de saisie.\n");
                    libererToutesLesFormes(formes, nombreFormes);
                    return EXIT_FAILURE;
                }
                break;
            case 5:
                if (exporterToutesLesFormesSVG(formes, nombreFormes))
                    printf("Fichier formes.svg cree.\n");
                else
                    fprintf(stderr, "Erreur : impossible d'ecrire formes.svg.\n");
                break;
            default:
                printf("Choix invalide. Reessaie.\n");
                break;
        }
    } while (choix != 0);

    libererToutesLesFormes(formes, nombreFormes);
    return EXIT_SUCCESS;
}