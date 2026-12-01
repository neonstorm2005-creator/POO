# Jeu de la Vie (C++ / SFML) — Projet POO

Implémentation orientée objet du Jeu de la Vie de John Conway en C++17, avec un mode console et une interface graphique (SFML 3).

## Architecture & Design Patterns
- **State** : l'état d'une cellule (`EtatVivant`, `EtatMort`, `EtatObstacle`) calcule lui-même l'état suivant. Les états sont partagés entre toutes les cellules (`instance()`).
- **Strategy** : les règles (`RegleDeVie`, `RegleConway`) et le voisinage (`Topologie`, `TopologiePlane`, `TopologieTorique`) sont interchangeables.
- **Observer** : la `Simulation` prévient ses observateurs (`InterfaceConsole`, `InterfaceGraphique`) à chaque génération, sans les connaître.

Trois couches : présentation (interfaces), métier (simulation, grille, cellules, états, règles, topologies), données (`LecteurGrille`, `EcrivainGrille`).
Les diagrammes UML (PlantUML) sont dans `docs/`.

## Compilation

### Prérequis
- `clang++` compatible C++17
- SFML 3 (vérifier la version installée : le code utilise l'API de SFML 3)

### Commandes
```bash
make              # construit ./main
make main-debug   # version de débogage
make test         # compile et lance les tests unitaires (sans SFML)
make clean        # supprime les fichiers générés
```

## Utilisation
```bash
./main examples/glider.txt --console 40            # 40 générations, sorties dans glider_out/
./main examples/glider.txt --console 40 --torique  # bords reliés (tore)
./main examples/glider.txt --gui 100               # fenêtre SFML, 100 ms entre générations
```
En mode graphique : `Espace` met en pause, `+` accélère, `-` ralentit. La simulation s'arrête seule quand la grille ne change plus (« stable » dans le titre de la fenêtre).

Format d'un fichier : `largeur hauteur`, puis les lignes de valeurs (0 morte, 1 vivante, 2 obstacle mort, 3 obstacle vivant).
En mode console, chaque génération est écrite dans `<nom_du_fichier>_out/generation_<n>.txt`.
