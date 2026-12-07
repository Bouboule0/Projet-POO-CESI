# Projet-POO-CESI
Github du projet POO du CESI (2026/2027)

# Etape du projet 
| N° | Etape | Etat |
| --- | --- | --- |
| 0 | Diagramme de Classe | ✅ |
| 1 | Implémentation et amélioration des diagrammes existant | 🚧 |
| 2 | Organiser le repot GitHub | 🚧 |
| 3 | Programme : application console et graphique fonctionnels mettant en œuvre les principes de la programmation orientée objet | 🚧 |
| 4 | Implémentation des tests unitaires capable de vérifier la validité de la grille calculée à une itération *t* | 🚧 |
| 5 | Validé le bon fonctionnement du projet | 🚧 |

# Fonctionnement du jeu
![Animation du jeu de la vie de Conway](jeu-de-la-vie.gif)
--------------
Nous utiliserons donc les règles suivantes : 
- Une cellule prend vie avec exactement 3 voisines (🟩)
- Une cellule survie avec 2 ou 3 voisines (⬛)
- Une cellule meurt si elle est entourée < 2 voisines ou > 3 voisines (🟥)

--------------
Le jeu fonctionne de génération en génération, à chaque génération on calcul qu'elle cellule disparaisse, prenne vie ou reste en vie.

# Implémentation du jeu en C++
## Version pédagogique simplifiée

Cette version garde les notions de POO demandées tout en réduisant le nombre
de composants :

- encapsulation : l'état d'une `Cell` et les données de `Grid` sont privés ;
- composition : `Game` possède une `Grid`, qui contient les `Cell` ;
- héritage et polymorphisme : `AliveState` et `DeadState` héritent de `CellState` ;
- polymorphisme des règles : `ConwayRule` hérite de `Rule` ;
- affichages séparés du calcul : `ConsoleView` et `SfmlView` héritent de `View`.

Les extensions bonus (obstacles, grille torique, motifs au clavier et parallélisme)
ne sont pas incluses dans cette version simplifiée.

## Pré-requis

- Ubuntu ou Ubuntu sous WSL
- clang++ avec C++17
- SFML 3.0.2 (Graphics, Window et System)
- pkg-config, si les fichiers pkg-config de SFML sont installés

## Compiler

Dans le dossier `JeuDeLaVieSimple/` :

```bash
make
```

## Exécuter

Mode console, 10 générations :

```bash
./jeu-de-la-vie data/glider.txt console 10
```

Mode graphique, jusqu'à 500 générations, avec un intervalle initial de 150 ms :

```bash
./jeu-de-la-vie data/glider.txt gui 500 150
```

Dans la fenêtre, + accélère, - ralentit et Échap ferme la fenêtre.
L'intervalle est limité entre 20 ms et 2000 ms. Après la fin de l'évolution,
la dernière grille reste affichée jusqu'à la fermeture de la fenêtre.

Les résultats du mode console sont enregistrés dans `glider_out/`, un fichier
`generation_N.txt` par génération.

## Lancer les fonctions de test intégrées

```bash
./jeu-de-la-vie --test
```

Les tests vérifient le bloc stable, le clignotant et une grille vide. La
fonction `testGridAfterIterations` reçoit la grille de départ, la grille
attendue et le nombre d'itérations.

## Architecture du projet 🏗️

```
Projet-POO-CESI/
├── README.md
├── jeu-de-la-vie.gif
│
├── docs/
│   └── uml/
│       ├── Class_Diagram.puml
│       ├── Activity_Diagram.puml
│       └── Sequence_Diagram.puml
│
└── JeuDeLaVieSimple/             # Version simplifiée du jeu
    ├── Makefile                  # Build avec clang++ (C++17) + SFML
    ├── README.md                 # Compilation, exécution et tests
    ├── .gitignore                # binaire, *_out/, *.o
    │
    ├── include/life/             # En-têtes (.hpp)
    │   ├── Cell.hpp              # Cell + CellState, AliveState, DeadState
    │   ├── Grid.hpp              # Grille 2D de cellules + calcul des voisins
    │   ├── Game.hpp              # Évolution génération par génération, stabilité
    │   ├── Rule.hpp              # Interface Rule + ConwayRule (B3/S23)
    │   ├── GridFile.hpp          # Lecture du fichier d'entrée / écriture des sorties
    │   ├── View.hpp              # Interface d'affichage : render(const Grid&)
    │   ├── ConsoleView.hpp       # Mode console
    │   ├── SfmlView.hpp          # Mode graphique SFML (vitesse réglable)
    │   ├── GameTests.hpp         # Tests : grille attendue après n itérations
    │   └── Application.hpp       # Lecture des arguments, choix du mode
    │
    ├── src/                      # Implémentations (.cpp) correspondantes
    │   └── main.cpp              # Point d'entrée : Application().run(argc, argv)
    │
    └── data/                     # Fichiers d'entrée d'exemple
        └── glider.txt
```

## Rôle des différents composants
| Composant | Responsabilité | Dépendance |
| --- | --- | --- |
| `Cell` / `CellState` | État d'une cellule (vivante ou morte) | ❌ |
| `Rule` / `ConwayRule` | Calcul du prochain état d'une cellule | ❌ |
| `Grid` | Grille de cellules, voisins (grille à bords), génération suivante | `Cell`, `Rule` |
| `Game` | Avance d'une génération, compte les itérations, détecte la stabilité | `Grid`, `Rule` |
| `GridFile` | Lecture du fichier d'entrée et écriture des sorties | `Grid` |
| `View` / `ConsoleView` / `SfmlView` | Affichage console ou SFML | `Grid` (lecture seule) |
| `GameTests` | Vérifie la grille obtenue après *n* itérations | `Game`, `ConwayRule` |
| `Application` | Lecture des arguments, choix du mode, assemblage | tous |

## Diagramme de classe correspondant
```mermaid
classDiagram
    class Application {
        +run(argc, argv) int
        -printUsage(executable)$
    }
    class Game {
        -Grid grid_
        -const Rule& rule_
        -size_t iteration_
        -bool stable_
        +step() bool
        +grid() const Grid&
        +iteration() size_t
        +isStable() bool
    }
    class Grid {
        -vector~vector~Cell~~ cells_
        +rows() size_t
        +columns() size_t
        +at(row, column) const Cell&
        +setAlive(row, column, alive)
        +aliveNeighbors(row, column) size_t
        +nextGeneration(const Rule&) Grid
        +sameState(const Grid&) bool
    }
    class Cell {
        -shared_ptr~const CellState~ state_
        +isAlive() bool
        +setAlive(alive)
    }
    class CellState {
        <<abstract>>
        +isAlive()* bool
    }
    class AliveState {
        +instance()$ shared_ptr~const CellState~
    }
    class DeadState {
        +instance()$ shared_ptr~const CellState~
    }

    class Rule {
        <<interface>>
        +nextAlive(currentlyAlive, aliveNeighbors)* bool
    }
    class ConwayRule

    class GridFile {
        +load(path)$ Grid
        +save(const Grid&, path)$
    }

    class View {
        <<interface>>
        +render(const Grid&)*
    }
    class ConsoleView
    class SfmlView {
        +processEvents(interval)
        +isOpen() bool
    }

    Game *-- Grid
    Game --> Rule
    Grid *-- Cell
    Grid ..> Rule : utilise
    Cell --> CellState
    CellState <|-- AliveState
    CellState <|-- DeadState
    Rule <|.. ConwayRule
    View <|.. ConsoleView
    View <|.. SfmlView
    View ..> Grid : lit
    GridFile ..> Grid : crée / écrit
    Application ..> Game
    Application ..> GridFile
    Application ..> View
```
