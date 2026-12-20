# Moteur de raisonnement logique en C

![Schéma du moteur de raisonnement en C](./assets/visuel-projet.svg)

## Le projet

Nous avons réalisé en binôme deux versions d’un moteur de raisonnement en C. Un problème décrit les faits de départ, le but à atteindre et les actions possibles. Le programme cherche des actions dont les conditions sont réunies, puis met les faits à jour.

## Comment une règle fonctionne

Chaque action contient des préconditions, des faits à ajouter et des faits à retirer. Si toutes les préconditions sont présentes, l’action peut produire un nouvel état. Le but est atteint lorsque tous les faits demandés sont présents.

Dans `monkeys.txt`, le singe doit atteindre les bananes. Il peut notamment déplacer une chaise, monter dessus, prendre les bananes puis les manger. Le programme affiche les règles appliquées et indique si le but a été atteint.

## Les deux versions

- `code1.c` applique une règle à chaque étape et évite de réutiliser une règle déjà appliquée. Si aucune règle ne convient avant d’atteindre le but, la recherche s’arrête.
- `code2.c` conserve les états explorés sur le chemin courant. Quand une piste est bloquée, il revient à l’état précédent pour essayer une autre règle. L’ordre des règles est mélangé au démarrage, donc le chemin affiché peut varier.

## Les fichiers d’exemple

- `monkeys.txt` décrit le problème du singe et des bananes.
- `school.txt` décrit les actions nécessaires pour emmener un enfant à l’école.
- `blocs.txt` porte sur le déplacement de blocs.
- `berger.txt` décrit la traversée du loup, de la chèvre et du chou.

Les lignes `start` et `finish` donnent le départ et le but. Chaque bloc d’action contient ensuite `preconds`, `add` et `delete`.

## Essayer dans le navigateur

[Ouvrir le moteur de raisonnement](https://mohamed-said-goubrid.github.io/moteur-raisonnement-c/)

La page permet de choisir un exemple et de lire les étapes affichées. Elle exécute les programmes C compilés en WebAssembly.

## Lancer une version téléchargée

- [Windows 64 bits](./applications/moteur-windows-x64.zip?raw=1) — extraire l’archive et ouvrir `Lancer-Moteur.bat`.
- [Linux 64 bits](./applications/moteur-linux-x64.tar.gz?raw=1) — extraire l’archive et lancer `./Lancer-Moteur.sh`.
## Compiler depuis les sources

Avec GCC sous Linux, depuis la racine du dépôt

```sh
gcc -std=gnu11 code1.c -o moteur-simple
gcc -std=gnu11 code2.c -o moteur-retour-arriere
./moteur-simple
./moteur-retour-arriere
```

Les programmes ouvrent leur fichier depuis le dossier courant. Dans les sources fournies, `code1.c` lit `monkeys.txt` et `code2.c` lit `blocs.txt`.

## Fichiers de la démonstration

La page se trouve dans `docs/`. Les exemples utilisés par la page sont dans `docs/examples/`. Pour reconstruire les fichiers WebAssembly avec Zig 0.15.2

```sh
zig cc -Os -target wasm32-wasi -lc code1.c -o docs/wasm/code1.wasm
zig cc -Os -target wasm32-wasi -lc code2.c -o docs/wasm/code2.wasm
```

La bibliothèque [browser_wasi_shim](https://github.com/bjorn3/browser_wasi_shim) fournit les entrées et sorties utilisées par la page. Ses licences sont dans `docs/vendor/`.
