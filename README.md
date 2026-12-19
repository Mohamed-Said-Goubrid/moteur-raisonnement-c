# Moteur de raisonnement logique en C

## Essayer le projet

- [Exécuter le moteur C dans le navigateur](https://mohamed-said-goubrid.github.io/moteur-raisonnement-c/)
- [Télécharger la version Windows 64 bits](./applications/moteur-windows-x64.zip?raw=1) — extraire l’archive puis ouvrir `Lancer-Moteur.bat`.
- [Télécharger la version Linux 64 bits](./applications/moteur-linux-x64.tar.gz?raw=1) — extraire l’archive puis lancer `./Lancer-Moteur.sh`.

Le menu propose les programmes et leurs exemples. La démonstration en ligne exécute les programmes C compilés en WebAssembly avec les fichiers d’exemple du projet.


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

## Démonstration web

Les fichiers de la démonstration se trouvent dans `docs/`. Les modules WebAssembly ont été compilés depuis `code1.c` et `code2.c` avec Zig 0.15.2.

```sh
zig cc -Os -target wasm32-wasi -lc code1.c -o docs/wasm/code1.wasm
zig cc -Os -target wasm32-wasi -lc code2.c -o docs/wasm/code2.wasm
```

La bibliothèque [browser_wasi_shim](https://github.com/bjorn3/browser_wasi_shim) fournit les entrées et sorties dans le navigateur. Ses licences figurent dans `docs/vendor/`.
