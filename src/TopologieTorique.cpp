// TopologieTorique : on fait le tour de la grille.
#include "TopologieTorique.h"

TopologieTorique::TopologieTorique(int largeurGrille, int hauteurGrille) : Topologie(largeurGrille, hauteurGrille) {}

std::optional<Position> TopologieTorique::resoudre(Position p, int dx, int dy) const {
    // On ajoute la largeur pour ne pas avoir de nombre négatif.
    // Exemple : (0 - 1 + 10) % 10 = 9.
    Position voisine = {(p.x + dx + largeur) % largeur, (p.y + dy + hauteur) % hauteur};
    return voisine;
}
