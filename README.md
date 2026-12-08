# Projet-POO-CESI
Github du projet POO du CESI (2026/2027)

# Etape du projet 
| N° | Etape | Etat |
| --- | --- | --- |
| 0 | Diagramme de Classe | ✅ |
| 1 | Implémentation et amélioration des diagrammes existant | ✅ |
| 2 | Organiser le repot GitHub | ✅ |
| 3 | Programme : application console et graphique fonctionnels mettant en œuvre les principes de la programmation orientée objet | ✅ |
| 4 | Implémentation des tests unitaires capable de vérifier la validité de la grille calculée à une itération *t* | ✅ |
| 5 | Validé le bon fonctionnement du projet | ✅ |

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

Mode graphique infini : la simulation ne s'arrête que lorsque le joueur ferme
la fenêtre (Échap), même si la grille devient stable :

```bash
./jeu-de-la-vie data/glider.txt gui infini 150
```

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

Les résultats du mode console sont enregistrés dans `glider_out/`, un fichier
`generation_N.txt` par génération.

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

## Tests unitaires 🧪

Les tests vérifient que la grille calculée après *t* itérations est bien celle
attendue. Ils sont intégrés à l'exécutable : pas besoin de bibliothèque de test.

### Lancer les tests

Dans le dossier `JeuDeLaVieSimple/`, après `make` :

```bash
./jeu-de-la-vie --test
```

Résultat attendu :

```
[OK] Le bloc reste stable
[OK] Le clignotant tourne apres une generation
[OK] Le clignotant revient apres deux generations
[OK] La grille vide reste vide
```

Le programme renvoie le code `0` si tous les tests passent et `1` si au moins un
échoue (`[ECHEC]`) : il peut donc être utilisé dans un script ou une CI.

### Cas testés

| Test | Grille de départ | Itérations | Grille attendue | Ce qui est vérifié |
| --- | --- | --- | --- | --- |
| Bloc | carré 2×2 | 8 | identique | une structure stable ne change pas |
| Clignotant | ligne horizontale de 3 | 1 | ligne verticale de 3 | naissance et mort des cellules |
| Clignotant | ligne horizontale de 3 | 2 | identique | oscillateur de période 2 |
| Grille vide | 3×3 vide | 4 | vide | aucune cellule n'apparaît sans voisines |

### Fonctionnement

Chaque test appelle :

```cpp
bool testGridAfterIterations(const Grid& initial,
                             const Grid& expected,
                             std::size_t iterations);
```

Elle crée un `Game` avec la grille de départ et la règle de Conway, appelle
`step()` *iterations* fois, puis compare le résultat à la grille attendue avec
`Grid::sameState`.

### Ajouter un test

Dans `runGameTests` (`src/GameTests.cpp`), décrire les grilles ligne par ligne
(`1` = vivante, `0` = morte), puis appeler `check` :

```cpp
const Grid depart = makeGrid({"000", "111", "000"});
const Grid attendu = makeGrid({"010", "010", "010"});
check("Mon nouveau test",
      testGridAfterIterations(depart, attendu, 1));
```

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
    │   ├── SfmlView.hpp          # Mode graphique SFML (clavier, titre d'état)
    │   ├── SimulationControl.hpp # Vitesse et pause réglables en temps réel
    │   ├── GameTests.hpp         # Tests : grille attendue après n itérations
    │   └── Application.hpp       # Lecture des arguments, choix du mode
    │
    ├── src/                      # Implémentations (.cpp) correspondantes
    │   └── main.cpp              # Point d'entrée : Application().run(argc, argv)
    │
    └── data/                     # Grilles d'entrée (voir « Configurations fournies »)
        ├── glider.txt, blinker.txt, pulsar.txt, glider_gun.txt…  # motifs connus
        └── aleatoire_*.txt       # configurations aléatoires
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
| `SimulationControl` | Intervalle entre deux générations et pause, modifiés au clavier | ❌ |
| `GameTests` | Vérifie la grille obtenue après *n* itérations | `Game`, `ConwayRule` |
| `Application` | Lecture des arguments, choix du mode (dont le mode infini), boucle graphique | tous |

## Diagramme de classe correspondant
```mermaid
classDiagram
    class Application {
        +run(argc, argv) int
        -printUsage(executable)$
        -runGraphical(game, maxIterations, interval)$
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
        +processEvents(SimulationControl&)
        +showStatus(generation, control, infinite, finished)
        +isOpen() bool
    }
    class SimulationControl {
        -milliseconds interval_
        -bool paused_
        +interval() milliseconds
        +isPaused() bool
        +faster()
        +slower()
        +togglePause()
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
    Application ..> SimulationControl
    SfmlView ..> SimulationControl : modifie
```

## Diagramme de séquence

Qui appelle qui, et dans quel ordre, pendant une exécution
(source PlantUML : [docs/uml/Sequence_Diagram.puml](docs/uml/Sequence_Diagram.puml)).

```mermaid
sequenceDiagram
    actor Utilisateur
    participant Application
    participant GridFile
    participant Game
    participant Grid
    participant Vue as Vue (console ou SFML)

    Utilisateur->>Application: lance le programme (fichier, mode)
    Application->>GridFile: charge la grille
    GridFile-->>Application: grille initiale
    Application->>Game: crée le jeu (grille, règle)
    Application->>Vue: affiche la grille initiale

    alt mode console
        loop jusqu'au maximum ou à une grille stable
            Application->>Game: step()
            Game->>Grid: calcule la génération suivante
            Grid-->>Game: nouvelle grille
            Application->>Vue: affiche la grille
            Application->>GridFile: enregistre la génération
        end
    else mode gui
        loop tant que la fenêtre est ouverte
            Utilisateur->>Vue: clavier (vitesse, pause, Échap)
            opt pas en pause et intervalle écoulé
                Application->>Game: step()
                Game->>Grid: calcule la génération suivante
                Grid-->>Game: nouvelle grille
                Application->>Vue: affiche la grille
            end
        end
        Note right of Application: en mode infini, seul l'utilisateur arrête la simulation
    end
```

## Diagramme d'activité

Déroulement du programme, du lancement à la fin
(source PlantUML : [docs/uml/Activity_Diagram.puml](docs/uml/Activity_Diagram.puml)).

```mermaid
flowchart TD
    debut([Début]) --> lire["Lire les arguments et charger la grille"]
    lire --> valide{"Arguments et fichier valides ?"}
    valide -- non --> erreur["Afficher une erreur"] --> fin([Fin])
    valide -- oui --> creer["Créer le jeu (grille + règle de Conway)"]
    creer --> mode{"Mode ?"}

    mode -- console --> limite{"Nombre maximal atteint ou grille stable ?"}
    limite -- non --> calculC["Calculer la génération suivante"]
    calculC --> enregistrer["Afficher et enregistrer la grille"] --> limite
    limite -- oui --> fin

    mode -- gui --> ouvrir["Ouvrir la fenêtre"] --> ouverte{"Fenêtre ouverte ?"}
    ouverte -- non --> fin
    ouverte -- oui --> clavier["Traiter le clavier (vitesse, pause, Échap)"]
    clavier --> pause{"En pause ou terminé ?"}
    pause -- oui --> ouverte
    pause -- non --> intervalle{"Intervalle écoulé ?"}
    intervalle -- non --> ouverte
    intervalle -- oui --> calculG["Calculer et afficher la génération suivante"] --> ouverte
```

En mode infini, la simulation ne se termine que lorsque le joueur ferme la fenêtre.
