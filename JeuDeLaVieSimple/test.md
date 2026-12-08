# Tests unitaires du Jeu de la vie 🧪

Ce document explique les **20 tests** du projet : ce que chacun vérifie et
pourquoi c'est important.

## Lancer les tests

Dans le dossier `JeuDeLaVieSimple/` :

```bash
make
```

```bash
./jeu-de-la-vie --test
```

Chaque test affiche `[OK]` s'il réussit ou `[ECHEC]` s'il échoue, puis un résumé
`20/20 tests reussis`. Le programme renvoie le code `0` si tous les tests
passent et `1` sinon : il peut donc être utilisé dans un script ou une CI.

Les tests sont intégrés à l'exécutable : aucune bibliothèque de test n'est
nécessaire. Le code se trouve dans `src/GameTests.cpp`, avec une fonction par
classe testée.

## Les outils utilisés par les tests

| Outil | Rôle |
| --- | --- |
| `TestReport` | affiche `[OK]` ou `[ECHEC]` pour chaque test, compte les réussites et affiche le résumé |
| `makeGrid({"010", "111"})` | construit une grille à partir de lignes de texte : `1` = vivante, `0` = morte |
| `throws<Exception>(action)` | vérifie qu'une action lève bien l'exception attendue |
| `testGridAfterIterations(initial, attendue, t)` | crée un `Game` avec la règle de Conway, appelle `step()` *t* fois et compare le résultat à la grille attendue |

## Les 20 tests

### 1. `Cell` : la cellule (2 tests)

| # | Test | Ce qui est vérifié |
| --- | --- | --- |
| 1 | Une cellule est morte à sa création | Le constructeur par défaut donne une cellule morte : une grille neuve est donc vide. |
| 2 | `setAlive()` rend la cellule vivante puis morte | Changer l'état fonctionne dans les deux sens. L'état est privé (encapsulation) et ne se modifie que par cette méthode. |

### 2. `ConwayRule` : la règle du jeu (3 tests)

Ces tests appellent la règle à travers une référence vers la classe de base
`Rule`, ce qui vérifie aussi le **polymorphisme**.

| # | Test | Ce qui est vérifié |
| --- | --- | --- |
| 3 | Une cellule morte avec 3 voisines naît | Naissance avec exactement 3 voisines, mais pas avec 2. |
| 4 | Une cellule vivante avec 2 ou 3 voisines survit | Survie. |
| 5 | Une cellule vivante avec moins de 2 ou plus de 3 voisines meurt | Mort par isolement (1 voisine) et par surpopulation (4 voisines). |

### 3. `Grid` : la grille (4 tests)

| # | Test | Ce qui est vérifié |
| --- | --- | --- |
| 6 | Une nouvelle grille a la bonne taille et des cellules mortes | `rows()` et `columns()` renvoient les dimensions demandées, et toutes les cellules sont mortes. |
| 7 | Une taille nulle ou un accès hors de la grille sont refusés | Une grille de 0 ligne lève `invalid_argument`, et `at()` hors des limites lève `out_of_range` : le programme ne lit jamais en dehors de la mémoire. |
| 8 | `aliveNeighbors()` : 8 au centre, 5 sur un bord, 3 dans un coin | Dans une grille 3×3 pleine, le comptage des voisines est correct partout. Les bords ne sont pas reliés entre eux (la grille n'est pas torique). |
| 9 | `nextGeneration()` calcule la suite sans modifier l'original | Le clignotant horizontal devient vertical, et la grille de départ reste intacte : toutes les cellules sont calculées à partir de la même génération. |

### 4. `Game` : le déroulement du jeu (3 tests)

| # | Test | Ce qui est vérifié |
| --- | --- | --- |
| 10 | `iteration()` compte les appels à `step()` | Le compteur démarre à 0 et vaut 2 après deux appels. |
| 11 | `step()` indique si la grille a changé | `step()` renvoie vrai pour le clignotant, qui change, et faux pour le bloc, qui ne change pas. C'est ce qui arrête le mode console. |
| 12 | `isStable()` devient vrai quand la grille ne change plus | Le bloc est détecté comme stable, le clignotant non. |

### 5. La grille à l'itération *t* (4 tests)

Ces tests répondent à la consigne du projet : vérifier la grille calculée après
*t* itérations. Chacun part d'un motif connu dont on sait exactement ce qu'il
devient.

| # | Test | Grille de départ | *t* | Grille attendue |
| --- | --- | --- | --- | --- |
| 13 | Le bloc reste stable | carré 2×2 | 8 | identique |
| 14 | Le clignotant devient vertical | ligne horizontale de 3 | 1 | ligne verticale de 3 |
| 15 | Le clignotant revient à l'horizontale | ligne horizontale de 3 | 2 | identique (période 2) |
| 16 | Le planeur se décale en diagonale | planeur | 4 | même planeur, une case plus bas et plus à droite |

Le planeur est le test le plus complet : il fait intervenir des naissances, des
morts et des survies à chaque génération.

### 6. `GridFile` : les fichiers (2 tests)

Ces tests écrivent leurs fichiers dans le dossier temporaire du système et les
suppriment à la fin.

| # | Test | Ce qui est vérifié |
| --- | --- | --- |
| 17 | `save()` puis `load()` redonne la même grille | Une grille enregistrée puis relue est identique : le format d'écriture et celui de lecture sont compatibles. |
| 18 | `load()` refuse un fichier absent ou une valeur autre que 0/1 | Un fichier introuvable ou contenant un `2` lève `runtime_error` au lieu de produire une grille fausse. |

### 7. `SimulationControl` : la vitesse en mode graphique (2 tests)

| # | Test | Ce qui est vérifié |
| --- | --- | --- |
| 19 | `faster()` réduit l'intervalle et `slower()` l'augmente | Les touches `+` et `-` ont bien l'effet attendu. |
| 20 | L'intervalle reste entre 20 et 2000 ms | Même après 100 appuis dans un sens puis dans l'autre, l'intervalle ne sort jamais de ses bornes. |

## Ce qui n'est pas testé

- **`SfmlView`** : il faudrait ouvrir une vraie fenêtre et simuler des appuis sur
  les touches, ce qui n'est pas possible dans un test automatique.
- **`ConsoleView` et `Application`** : leur code est simple (affichage, lecture
  des arguments) et ils sont vérifiés en lançant le programme.

## Les tests détectent-ils vraiment les erreurs ?

Pour le vérifier, on peut casser volontairement la règle dans `Rule.hpp`, par
exemple en faisant naître une cellule avec 2 voisines au lieu de 3. On obtient
alors `12/20 tests reussis` et le code de retour `1` : 8 tests signalent l'erreur
(la règle, la grille, le jeu et les quatre motifs).

## Ajouter un test

Dans la fonction de la classe concernée (`src/GameTests.cpp`), appeler
`report.check` avec un nom et une condition qui doit être vraie :

```cpp
const Grid depart = makeGrid({"000", "111", "000"});
const Grid attendu = makeGrid({"010", "010", "010"});
report.check("Mon nouveau test",
             testGridAfterIterations(depart, attendu, 1));
```
