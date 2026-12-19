# Moteur de raisonnement logique en C

Projet universitaire réalisé en binôme autour d’un moteur qui explore des états à partir de faits et de règles. Deux programmes illustrent la recherche d’un but et l’exploration de possibilités.

## Principe

Une situation de départ est décrite par des faits. Une règle comporte des préconditions ainsi que des faits à ajouter ou à retirer. Lorsqu’une règle est applicable, elle produit un nouvel état. La recherche compare cet état au but recherché.

```mermaid
flowchart TD
    A[Lire les faits et les règles] --> B[Examiner une règle]
    B --> C{Règle applicable}
    C -->|Oui| D[Calculer le nouvel état]
    D --> E{But atteint}
    E -->|Oui| F[Afficher le résultat]
    E -->|Non| B
    C -->|Non| G[Explorer une autre possibilité]
    G --> B
```

## Versions et données

- `code1.c` propose un premier moteur et lit `monkeys.txt`.
- `code2.c` explore les états avec retour arrière et lit `blocs.txt`.
- `school.txt` et `berger.txt` fournissent d’autres exemples de problèmes.

Les fichiers de données décrivent l’état initial, le but et les règles avec leurs préconditions et leurs effets.

## Compiler et lancer

Avec GCC, depuis la racine du dépôt

```sh
gcc -std=gnu11 code1.c -o moteur-simple
gcc -std=gnu11 code2.c -o moteur-retour-arriere
./moteur-simple
./moteur-retour-arriere
```

Les programmes cherchent leurs fichiers de données dans le répertoire courant.

## Compétences mobilisées

Langage C · Structures de données · Lecture de fichiers · Représentation d’états · Recherche logique
