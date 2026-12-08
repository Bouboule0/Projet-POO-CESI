# Jeu de la vie — version pédagogique simplifiée

Cette version garde les notions de POO demandées tout en réduisant le nombre
de composants :

- encapsulation : l'état d'une Cell et les données de Grid sont privés;
- composition : Game possède une Grid, qui contient les Cell;
- héritage et polymorphisme : AliveState et DeadState héritent de CellState;
- polymorphisme des règles : ConwayRule hérite de Rule;
- affichages séparés du calcul : ConsoleView et SfmlView héritent de View.

Les extensions bonus (obstacles, grille torique, motifs clavier et parallélisme)
ne sont pas incluses dans cette version simplifiée.

## Pré-requis

- Ubuntu ou Ubuntu sous WSL
- clang++ avec C++17
- SFML 3.0.2 (Graphics, Window et System)
- pkg-config, si les fichiers pkg-config de SFML sont installés

## Compiler

Dans le dossier du projet :

    make

## Exécuter

Mode console, 10 générations :

    ./jeu-de-la-vie data/glider.txt console 10

Mode graphique, jusqu'à 500 générations, avec un intervalle initial de 150 ms :

    ./jeu-de-la-vie data/glider.txt gui 500 150

Mode graphique infini : la simulation ne s'arrête que lorsque le joueur ferme
la fenêtre (Échap), même si la grille devient stable :

    ./jeu-de-la-vie data/glider.txt gui infini 150

Le mode infini n'est disponible qu'en mode gui.

Commandes dans la fenêtre, prises en compte immédiatement :

| Touche | Action |
| --- | --- |
| `+` ou `↑` | accélère (intervalle réduit de 20 %) |
| `-` ou `↓` | ralentit (intervalle augmenté de 25 %) |
| `Espace` | pause / reprise |
| `Échap` | arrête la simulation et ferme la fenêtre |

L'intervalle est limité entre 20 ms et 2000 ms. La génération, l'intervalle
actuel, le mode infini et la pause sont affichés dans le titre de la fenêtre.
Hors mode infini, la dernière grille reste affichée après la fin de
l'évolution, jusqu'à la fermeture de la fenêtre.

Les résultats du mode console sont enregistrés dans glider_out/, un fichier
generation_N.txt par génération.

## Configurations fournies

Le dossier `data/` contient des grilles prêtes à l'emploi, à passer en premier
argument (par exemple `./jeu-de-la-vie data/pulsar.txt gui infini 100`).

**Motifs connus**

| Fichier | Taille | Type | Comportement attendu |
| --- | --- | --- | --- |
| `glider.txt` | 5×10 | vaisseau | planeur : avance en diagonale d'une case toutes les 4 générations |
| `blinker.txt` | 5×5 | oscillateur | clignotant, période 2 |
| `toad.txt` | 6×6 | oscillateur | crapaud, période 2 |
| `beacon.txt` | 6×6 | oscillateur | balise, période 2 |
| `pulsar.txt` | 17×17 | oscillateur | pulsar, période 3 |
| `pentadecathlon.txt` | 11×18 | oscillateur | pentadécathlon, période 15 |
| `lwss.txt` | 9×40 | vaisseau | petit vaisseau : avance vers la gauche de 2 cases toutes les 4 générations |
| `glider_gun.txt` | 50×80 | canon | canon à planeurs de Gosper : un nouveau planeur toutes les 30 générations |
| `diehard.txt` | 40×40 | mathusalem | disparaît entièrement à la génération 130 |
| `r_pentomino.txt` | 60×80 | mathusalem | 5 cellules qui évoluent très longtemps |
| `acorn.txt` | 100×150 | mathusalem | 7 cellules qui évoluent très longtemps |

**Configurations aléatoires** (tirées une fois pour toutes, donc reproductibles)

| Fichier | Taille | Cellules vivantes au départ |
| --- | --- | --- |
| `aleatoire_petit.txt` | 20×20 | 30 % |
| `aleatoire_moyen.txt` | 50×50 | 25 % |
| `aleatoire_dense.txt` | 40×40 | 50 % |
| `aleatoire_grand.txt` | 100×150 | 20 % |

La grille a des bords : un vaisseau qui atteint un bord se transforme en débris,
et les mathusalems évoluent moins longtemps que sur une grille infinie.

## Tests unitaires

    ./jeu-de-la-vie --test

20 tests vérifient les classes principales (Cell, ConwayRule, Grid, Game,
GridFile, SimulationControl) et la grille calculée après t itérations (bloc,
clignotant, planeur). Le programme renvoie 0 si tous les tests passent, 1 sinon.
Chaque test est expliqué dans [test.md](test.md).
