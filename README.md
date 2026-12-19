# Moteur de raisonnement en C

Projet universitaire en binôme consacré à la représentation de faits et de règles, puis à la recherche d’une conclusion à partir de ces connaissances.

## Deux versions

- `code1.c` met en œuvre un premier moteur de raisonnement à partir du fichier `monkeys.txt`.
- `code2.c` propose une recherche avec retour arrière à partir du fichier `blocs.txt`.

Les autres fichiers texte fournissent des exemples de problèmes.

## Principe

```mermaid
flowchart TD
    A[Lire les faits et les règles] --> B[Examiner une règle]
    B --> C{Applicable}
    C -->|Oui| D[Mettre à jour les faits]
    C -->|Non| E[Examiner une autre possibilité]
    D --> F{But atteint}
    F -->|Oui| G[Afficher le résultat]
    F -->|Non| B
    E --> B
```

## Compilation et exécution

Avec GCC, depuis la racine du dépôt

```sh
gcc -std=gnu11 code1.c -o moteur-simple
gcc -std=gnu11 code2.c -o moteur-retour-arriere
./moteur-simple
./moteur-retour-arriere
```

Les programmes lisent leurs fichiers de données dans le répertoire courant.

## Compétences mobilisées

Langage C · Structures de données · Lecture de fichiers · Recherche et raisonnement logique
