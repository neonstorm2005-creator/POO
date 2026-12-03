# Jeu de la Vie (C++ / SFML) — Projet POO

Projet de programmation orientée objet du groupe 3 (CESI, CPI A2, 2026/2027) :
Mattéo Garbarini, Guillaume Clot et Gabriel Surian.

Implémentation en C++20 du jeu de la vie de John Conway, avec un mode console
et un mode graphique (SFML 3). Bonus réalisés : grille torique et cellules obstacles.

## Compilation

Prérequis : `clang++` et SFML 3.

```bash
make              # construit ./main
make main-debug   # version de débogage (-O0)
make test         # compile et lance les tests unitaires
make clean        # supprime les exécutables
```

## Utilisation

```bash
./main examples/sujet.txt --console 10            # écrit les 10 premières générations dans sujet_out/
./main examples/sujet.txt --console 10 --torique  # même chose sur une grille torique
./main examples/glider.txt --gui 100              # fenêtre SFML, 100 ms entre deux générations
```

- Mode console : chaque génération est écrite dans `<nom_du_fichier>_out/generation_<n>.txt`
  (la génération 0 est la grille de départ). Le programme s'arrête après N générations
  ou dès que la grille n'évolue plus.
- Mode graphique : `Espace` met en pause ou relance, `+` accélère, `-` ralentit.
  Quand la grille n'évolue plus, la simulation se met en pause (« stable » dans le titre).

## Format des fichiers

Première ligne : nombre de lignes puis nombre de colonnes. Ensuite, une valeur par case :
`0` morte, `1` vivante, `2` obstacle mort, `3` obstacle vivant (bonus). Exemple (sujet) :

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

En cas de fichier absent ou mal formé, le programme affiche un message d'erreur et s'arrête.

## Architecture (voir `docs/`)

- **Présentation** : `InterfaceConsole`, `InterfaceGraphique` (seule classe qui utilise SFML).
- **Métier** : `Simulation`, `Grille`, `Cellule`, `Position`, les états (`Etat`, `EtatVivant`,
  `EtatMort`, `EtatObstacle`), les règles (`RegleDeVie`, `RegleConway`) et les topologies
  (`Topologie`, `TopologiePlane`, `TopologieTorique`).
- **Données** : `LecteurGrille`, `EcrivainGrille`.
- `Application` lit les arguments et relie le tout.

Patrons utilisés : **State** (états des cellules), **Strategy** (règles et topologies),
**Observer** (`IObservateur`, prévenu à chaque génération).

## Organisation du dépôt

- `main.cpp`, `src/` : le programme (un `.h` et un `.cpp` par classe).
- `tests/` : les fonctions de tests unitaires (`testerGrille` reçoit la grille de départ,
  la grille attendue et le nombre d'itérations).
- `examples/` : grilles d'exemple (`sujet`, `glider`, `blinker`, `stable`, `obstacle`).
- `docs/` : diagrammes Mermaid (`.mmd`) : classes, séquences, activités.
