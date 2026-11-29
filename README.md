# Jeu de la Vie (C++ / SFML) — Projet POO

Implémentation orientée objet du Jeu de la Vie de John Conway en C++ standard, intégrant une interface graphique (SFML) et un mode console.

## Architecture & Design Patterns
- **State Pattern** : Gestion dynamique de l'état des cellules (`EtatVivant`, `EtatMort`, `EtatObstacle`).
- **Strategy Pattern** : Découplage des règles de calcul (`RegleConway`) et du calcul du voisinage (`TopologiePlanaire`, `TopologieTorique`).
- **Observer Pattern** : Séparation stricte entre le moteur de simulation (`Simulation`) et les vues (`InterfaceConsole`, `InterfaceGraphique`).

## Compilation et exécution

### Prérequis
- Compilateur compatible C++20 (`g++` ou `clang++`)
- Bibliothèque SFML 2.5+ (`libsfml-dev`)

### Compilation
```bash
make
```

## Utilisation
```bash
./main examples/glider.txt --console 40            # 40 générations, sorties dans glider_out/
./main examples/glider.txt --console 40 --torique  # bords reliés (tore)
./main examples/glider.txt --gui 100               # fenêtre SFML, 100 ms entre générations
```
Format d'un fichier : `largeur hauteur`, puis les lignes de valeurs (0 morte, 1 vivante, 2 obstacle mort, 3 obstacle vivant).
