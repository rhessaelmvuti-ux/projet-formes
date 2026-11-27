# Projet formes

Petit programme en C en ligne de commande pour créer et gérer des formes géométriques, puis les exporter dans un fichier SVG.

## Fonctionnalités

- Créer des carrés, des cercles et des lignes à partir de coordonnées.
- Afficher, modifier et supprimer les formes créées (jusqu’à 100 formes).
- Définir les couleurs de fond et de contour dans le programme.
- Exporter les formes dans `formes.svg` pour les ouvrir dans un navigateur ou un éditeur compatible SVG.

## Compilation et lancement

Avec GCC, compile les deux fichiers sources ensemble :

```bash
gcc main.c formes.c -o formes
```

Puis lance le programme :

```bash
./formes
```

Sous Windows avec GCC (par exemple dans MSYS2), tu peux produire et lancer `formes.exe` :

```powershell
gcc main.c formes.c -o formes.exe
.\formes.exe
```

Un exécutable Windows déjà compilé est également fourni dans le dépôt.

## Utilisation

Le menu permet de créer une forme, d’afficher la liste, de modifier ou supprimer une forme, puis d’exporter le dessin en SVG. Le fichier `formes.svg` présent dans le dépôt est un exemple d’export.

![Exemple d’export SVG](formes.svg)

## Fichiers

- `main.c` : menu, gestion des formes et export SVG.
- `formes.c` : création, affichage et écriture des formes.
- `formes.h` : structures et déclarations partagées.
- `formes.svg` : exemple de dessin exporté.
- `formes.exe` : exécutable Windows fourni avec le projet.
