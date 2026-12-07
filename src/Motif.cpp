// =============================================================================
// Motif.cpp
// Définition des motifs disponibles. Au-dessus de chacun, un petit dessin :
// X = case vivante, . = case vide. Les coordonnées sont {x, y}, avec (0, 0)
// en haut à gauche du dessin.
// =============================================================================
#include "Motif.h"
#include <cctype>   // std::tolower
#include <utility>  // std::move

// std::move ne copie pas la chaîne / le vector : il "transfère" leur contenu
// vers l'attribut. Le paramètre, qui ne sert plus après, se retrouve vide.
// Pour un motif de quelques cases ça ne change pas grand-chose, mais c'est
// une bonne habitude en C++ moderne.
Motif::Motif(std::string nomMotif, std::vector<Position> casesVivantes)
    : nom(std::move(nomMotif)), cellules(std::move(casesVivantes)) {}

const std::string& Motif::getNom() const {
    return nom;
}

const std::vector<Position>& Motif::getCellules() const {
    return cellules;
}

// La liste entre accolades {{1, 0}, {2, 1}, ...} construit directement le
// vector<Position> : chaque {x, y} intérieur devient une Position.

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
    // tolower met la lettre en minuscule : 'P' et 'p' donnent le même motif.
    // Le cast en unsigned char est la façon correcte d'appeler tolower : lui
    // passer un char négatif (lettre accentuée par exemple) serait un comportement indéfini.
    switch (std::tolower(static_cast<unsigned char>(lettre))) {
        // Un Motif renvoyé est automatiquement emballé dans un optional "plein".
        case 'p': return planeur();
        case 'c': return clignotant();
        case 'b': return bloc();
        case 'v': return vaisseau();
        // std::nullopt = optional vide : aucune touche reconnue.
        default: return std::nullopt;
    }
}
