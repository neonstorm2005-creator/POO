#include "TopologieTorique.h"

TopologieTorique::TopologieTorique(int largeurGrille, int hauteurGrille) : Topologie(largeurGrille, hauteurGrille) {}

std::optional<Position> TopologieTorique::resoudre(Position p, int dx, int dy) const {
    // dx et dy valent -1, 0 ou 1. On ajoute largeur (ou hauteur) avant le modulo
    // pour ne jamais avoir de nombre négatif : par exemple (0 - 1 + 10) % 10 = 9.
    Position voisine = {(p.x + dx + largeur) % largeur, (p.y + dy + hauteur) % hauteur};
    return voisine;
}
