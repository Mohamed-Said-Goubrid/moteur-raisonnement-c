# Moteur de raisonnement logique en C

![Schéma du moteur de raisonnement en C](./assets/visuel-projet.svg)

Nous avons réalisé ce projet en binôme. Le programme part d’une liste de faits, applique des règles et cherche à atteindre un objectif. Les exemples sont décrits dans des fichiers texte.

## Essayer un exemple

[**Lancer le moteur dans le navigateur**](https://mohamed-said-goubrid.github.io/moteur-raisonnement-c/)

On peut choisir un problème et lire les étapes affichées par le programme. La page exécute les deux programmes C compilés en WebAssembly.

Pour les lancer sur son ordinateur

- [Windows 64 bits](./applications/moteur-windows-x64.zip?raw=1) — extraire l’archive et ouvrir `Lancer-Moteur.bat`.
- [Linux 64 bits](./applications/moteur-linux-x64.tar.gz?raw=1) — extraire l’archive et lancer `./Lancer-Moteur.sh`.

Le menu permet de choisir le programme et le problème.

## Les deux versions

- `code1.c` applique les règles au fur et à mesure. Il est prévu pour les exemples des singes et de l’école.
- `code2.c` explore plusieurs états et revient en arrière pour chercher une autre piste. Il peut aussi traiter les blocs et le problème du loup, de la chèvre et du chou.

Les fichiers `monkeys.txt`, `school.txt`, `blocs.txt` et `berger.txt` donnent les faits de départ, le but et les règles. Chaque règle indique ce qui doit être vrai, les faits à ajouter et ceux à retirer.

## Compiler depuis les sources

Avec GCC, depuis la racine du dépôt

```sh
gcc -std=gnu11 code1.c -o moteur-simple
gcc -std=gnu11 code2.c -o moteur-retour-arriere
./moteur-simple
./moteur-retour-arriere
```

Les programmes lisent leur fichier d’exemple dans le dossier courant. `code1.c` attend `monkeys.txt` et `code2.c` attend `blocs.txt`.

## Version dans le navigateur

La page et ses fichiers sont dans `docs/`. Les fichiers WebAssembly ont été compilés avec Zig 0.15.2.

```sh
zig cc -Os -target wasm32-wasi -lc code1.c -o docs/wasm/code1.wasm
zig cc -Os -target wasm32-wasi -lc code2.c -o docs/wasm/code2.wasm
```

La bibliothèque [browser_wasi_shim](https://github.com/bjorn3/browser_wasi_shim) est utilisée pour les entrées et sorties. Ses licences sont dans `docs/vendor/`.
