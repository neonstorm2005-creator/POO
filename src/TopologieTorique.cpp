// =============================================================================
// TopologieTorique.cpp
// Bonus 1 : grille torique.
// =============================================================================
#include "TopologieTorique.h"

// Comme pour TopologiePlane, on délègue l'initialisation au constructeur de Topologie.
TopologieTorique::TopologieTorique(int largeurGrille, int hauteurGrille) : Topologie(largeurGrille, hauteurGrille) {}

std::optional<Position> TopologieTorique::resoudre(Position p, int dx, int dy) const {
    // dx et dy valent -1, 0 ou 1. On ajoute largeur (ou hauteur) avant le modulo
    // pour ne jamais avoir de nombre négatif : par exemple (0 - 1 + 10) % 10 = 9.
    // (En C++, -1 % 10 vaut -1 et pas 9 : sans cette astuce on obtiendrait un
    // indice négatif.) À l'autre bord : (9 + 1 + 10) % 10 = 0, on revient au début.
    Position voisine = {(p.x + dx + largeur) % largeur, (p.y + dy + hauteur) % hauteur};
    return voisine;
}
