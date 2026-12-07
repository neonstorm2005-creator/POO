// Motif : formes connues du jeu de la vie.
#include "Motif.h"
#include <cctype>
#include <utility>

Motif::Motif(std::string nomMotif, std::vector<Position> casesVivantes)
    : nom(std::move(nomMotif)), cellules(std::move(casesVivantes)) {}

const std::string& Motif::getNom() const {
    return nom;
}

const std::vector<Position>& Motif::getCellules() const {
    return cellules;
}

// .X.
// ..X
// XXX
Motif Motif::planeur() {
    return Motif("planeur", {{1, 0}, {2, 1}, {0, 2}, {1, 2}, {2, 2}});
}

// XXX
Motif Motif::clignotant() {
    return Motif("clignotant", {{0, 0}, {1, 0}, {2, 0}});
}

// XX
// XX
Motif Motif::bloc() {
    return Motif("bloc", {{0, 0}, {1, 0}, {0, 1}, {1, 1}});
}

// .X..X
// X....
// X...X
// XXXX.
Motif Motif::vaisseau() {
    return Motif("vaisseau", {{1, 0}, {4, 0}, {0, 1}, {0, 2}, {4, 2}, {0, 3}, {1, 3}, {2, 3}, {3, 3}});
}

std::optional<Motif> Motif::pourLettre(char lettre) {
    switch (std::tolower(static_cast<unsigned char>(lettre))) {
        case 'p': return planeur();
        case 'c': return clignotant();
        case 'b': return bloc();
        case 'v': return vaisseau();
        default: return std::nullopt;
    }
}
