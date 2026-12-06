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

Dans la fenêtre, + accélère, - ralentit et Échap ferme la fenêtre.
L'intervalle est limité entre 20 ms et 2000 ms. Après la fin de l'évolution,
la dernière grille reste affichée jusqu'à la fermeture de la fenêtre.

Les résultats du mode console sont enregistrés dans glider_out/, un fichier
generation_N.txt par génération.

## Lancer les fonctions de test intégrées

    ./jeu-de-la-vie --test

Les tests vérifient le bloc stable, le clignotant et une grille vide. La
fonction testGridAfterIterations reçoit la grille de départ, la grille
attendue et le nombre d'itérations.
