# Jeu de la Vie (C++ / SFML) — Projet POO

Implémentation orientée objet du Jeu de la Vie de John Conway en C++ standard, avec un mode console (sorties dans des fichiers), une interface graphique (SFML) et un mode de vérification utilisé par les tests.

## Architecture & Design Patterns
- **State** : l'état d'une cellule est une hiérarchie de classes (`EtatVivant`, `EtatMort`, `EtatObstacle`). Chaque état sait calculer l'état suivant : aucun `if` sur l'état dans le code.
- **Poids mouche (Flyweight)** : les états sont immuables et partagés ; une grille d'un million de cellules ne contient que quelques objets `Etat`.
- **Strategy** : les règles de calcul (`RegleDeVie` → `RegleConway`) et la topologie du plateau (`Topologie` → `TopologiePlane`, `TopologieTorique`) sont deux hiérarchies indépendantes, remplaçables sans toucher au reste.
- **Observer** : `Simulation` ne connaît que l'interface `IObservateur` ; les vues (`InterfaceConsole`, `InterfaceGraphique`) s'y inscrivent. Le métier est donc totalement séparé de l'affichage.
- **Double tampon** : la génération suivante est calculée dans un tampon, puis échangée avec la grille courante.
- **Fabrique** : `Topologie::creer` construit la topologie demandée.

## Structure du dépôt
```
main.cpp            point d'entrée (appelle Application)
src/                code de l'application (une classe = un .h et un .cpp)
tests/              tests unitaires (mini-framework sans dépendance)
examples/           fichiers de grilles d'exemple
docs/               diagrammes UML (Mermaid, affichés directement par GitHub)
```

## Compilation et exécution

### Prérequis
- Compilateur compatible C++20 (`clang++` ; le code compile aussi avec `g++`)
- Bibliothèque SFML **2.6 ou 3** (`libsfml-dev`), seulement pour le mode graphique. Le code détecte la version installée.

### Compilation
```bash
make              # construit ./main
make main-debug   # version non optimisée, pour le débogage
make test         # construit et exécute les tests unitaires
make clean
```
Sans SFML installée, `make main LDLIBS=` et `make test LDLIBS=` fonctionnent : tout est utilisable sauf `--gui`, qui affiche alors un message d'erreur explicite.

## Utilisation
```bash
./main examples/glider.txt --console 40                       # 40 générations au plus
./main examples/glider.txt --console 40 --torique             # bords reliés (tore)
./main examples/glider.txt --gui 100                          # fenêtre SFML, 100 ms entre deux itérations
./main examples/blinker.txt --verifier attendue.txt 2         # compare la grille après 2 itérations
```
- **Console** : écrit la génération 0 puis chaque génération dans `<nom_du_fichier>_out/generation_<n>.txt` (ex. `glider_out/`). L'exécution s'arrête après N itérations ou dès que la grille ne change plus.
- **Vérification** : affiche `OK` ou `ÉCHEC` ; code de retour 0 (identique), 2 (différent), 1 (erreur).
- **Option `--torique`** : les bords opposés de la grille sont voisins. Sans l'option, les bords sont des limites.

### Commandes du mode graphique
| Touche | Action |
|---|---|
| Espace | pause / reprise |
| Haut, `+` ou `=` | itérations plus rapides (−10 ms) |
| Bas ou `-` | itérations plus lentes (+10 ms) |
| `B` `C` `G` `P` `V` | place un motif sous la souris (bloc, clignotant, grenouille, planeur, vaisseau) |
| Échap | quitter |

Le titre de la fenêtre indique la génération, le délai, et `PAUSE` ou `STABLE`. Quand la simulation est stable, elle cesse d'itérer ; placer un motif la relance.

## Format des fichiers
```
5 10                      <- nombre de lignes, puis nombre de colonnes
0 0 1 0 0 0 0 0 0 0       <- une ligne de valeurs par ligne de la grille
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```
Valeurs : `0` morte, `1` vivante. Extension « obstacles » : `2` obstacle mort, `3` obstacle vivant (un obstacle ne change jamais). Un fichier qui ne contient que des 0 et des 1 reste donc conforme à l'énoncé. Les fichiers écrits en mode console ont exactement le même format.

Toute anomalie (fichier absent, en-tête invalide, valeur interdite, valeurs manquantes ou en trop, grille de plus de 5000 cases de côté) est signalée par un message qui indique la ligne et la colonne fautives.

## Tests
`make test` exécute les tests unitaires (grille, règles, états, topologies, motifs, simulation, lecture/écriture de fichiers, ligne de commande de bout en bout). Le test demandé par l'énoncé est `Verificateur::grilleApresIterations(initiale, attendue, n, règle)` : il vérifie l'état de la grille après un nombre arbitraire d'itérations. Il est aussi accessible en ligne de commande avec `--verifier`.

## Extensions réalisées
- [x] Grille torique
- [x] Cellules obstacles
- [x] Placement de motifs pré-programmés au clavier
- [ ] Parallélisation du calcul des générations

## Diagrammes (docs/)
Diagramme de classes, diagrammes de séquence (console, graphique, vérification) et diagrammes d'activité (cycle principal, calcul d'une cellule).
