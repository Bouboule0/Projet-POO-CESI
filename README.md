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
## Architecture du projet 🏗️

```
JeuDeLaVie/
├── CMakeLists.txt              # Build (exécutable + tests)
├── README.md
├── .gitignore                  # build/, *_out/, binaires
│
├── docs/
│   └── uml/
│       ├── diagramme_classes.png
│       ├── diagramme_activite.png
│       └── diagramme_sequence.png
│
├── include/                    # En-têtes (.hpp)
│   ├── core/                   # ── Logique métier ──
│   │   ├── Cell.hpp            # Une cellule : possède un état + position
│   │   ├── CellState.hpp       # Classe abstraite des états
│   │   ├── AliveState.hpp      #   └ état vivant
│   │   ├── DeadState.hpp       #   └ état mort
│   │   ├── ObstacleState.hpp   #   └ état figé (bonus)
│   │   ├── Grid.hpp            # Grille 2D de cellules + calcul des voisins
│   │   └── Game.hpp            # Boucle d'itérations, détection de stabilité
│   │
│   ├── rules/                  # ── Règles (hiérarchie indépendante) ──
│   │   ├── Rule.hpp            # Interface : nextState(état, nbVoisins)
│   │   └── ConwayRule.hpp      # B3/S23 (règle classique)
│   │
│   ├── topology/               # ── Voisinage ──
│   │   ├── Neighborhood.hpp    # Interface de calcul des voisins
│   │   ├── BoundedNeighborhood.hpp   # Grille à bords
│   │   └── ToroidalNeighborhood.hpp  # Grille torique (bonus)
│   │
│   ├── io/                     # ── Entrées / sorties fichiers ──
│   │   ├── GridLoader.hpp      # Lit le fichier d'entrée → Grid
│   │   └── GridWriter.hpp      # Écrit une itération dans <fichier>_out/
│   │
│   ├── view/                   # ── Présentation (découplée) ──
│   │   ├── IView.hpp           # Interface : render(const Grid&)
│   │   ├── ConsoleView.hpp     # Mode console (écrit les n itérations)
│   │   └── SfmlView.hpp        # Mode graphique SFML (vitesse réglable)
│   │
│   ├── patterns/               # ── Motifs pré-programmés (bonus) ──
│   │   └── PatternLibrary.hpp  # Glider, Blinker… placés au clavier
│   │
│   └── app/
│       └── Application.hpp     # Parse les arguments, assemble les objets
│
├── src/                        # Implémentations (.cpp), même découpage
│   ├── core/  rules/  topology/  io/  view/  patterns/  app/
│   └── main.cpp                # Point d'entrée : Application(argc, argv).run()
│
├── tests/
│   └── GameTests.cpp           # Tests unitaires : grille attendue après n itérations
│
└── data/                       # Fichiers d'entrée d'exemple
    ├── glider.txt
    ├── blinker.txt
    └── obstacles.txt
```
## Rôle des différentes couche du projet
| Couche | Responsabilité | Dépendance |
| --- | --- | --- |
| ``core`` | Modèle du jeu : cellules, états, grille, boucle d'évolution | ``rules``, ``topology``
| ``rules`` | Calcul du prochain état d'une cellule | ❌
| ``topology`` | Quelles cellules sont voisines (bords de la map) | ❌
| ``io`` | Lecture du fichier d'entrée et écriture des sorties | ❌
| ``view`` | Affichage console ou en SFML | ``code`` (lecture seule)
| ``app`` | Lecture des arguments, choix du mode, assemblage | toutes

## Diagramme de classe correspondant 
```mermaid
classDiagram
    class Game {
        -Grid grid
        -unique_ptr~Rule~ rule
        -int iteration
        +step() bool
        +run(maxIter)
        +isStable() bool
    }
    class Grid {
        -int rows, cols
        -vector~Cell~ cells
        -unique_ptr~Neighborhood~ neighborhood
        +at(r, c) Cell&
        +aliveNeighbors(r, c) int
    }
    class Cell {
        -shared_ptr~CellState~ state
        +isAlive() bool
        +setState(state)
    }
    class CellState {
        <<abstract>>
        +isAlive()* bool
        +isMutable()* bool
    }
    class AliveState
    class DeadState
    class ObstacleState

    class Rule {
        <<interface>>
        +nextState(const CellState&, int)* shared_ptr~CellState~
    }
    class ConwayRule

    class Neighborhood {
        <<interface>>
        +neighbors(r, c, rows, cols)* vector~pair~
    }
    class BoundedNeighborhood
    class ToroidalNeighborhood

    class IView {
        <<interface>>
        +render(const Grid&)*
    }
    class ConsoleView
    class SfmlView

    Game *-- Grid
    Game o-- Rule
    Grid *-- Cell
    Grid o-- Neighborhood
    Cell --> CellState
    CellState <|-- AliveState
    CellState <|-- DeadState
    CellState <|-- ObstacleState
    Rule <|.. ConwayRule
    Neighborhood <|.. BoundedNeighborhood
    Neighborhood <|.. ToroidalNeighborhood
    IView <|.. ConsoleView
    IView <|.. SfmlView
    IView ..> Grid : lit
```

