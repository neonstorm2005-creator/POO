// =============================================================================
// RegleDeVie.h
// Classe abstraite : une règle du jeu de la vie.
// Elle répond à deux questions à partir du nombre de voisines vivantes :
//   - naitre()   : une cellule morte devient-elle vivante ?
//   - survivre() : une cellule vivante reste-t-elle vivante ?
// Pour changer de règle, il suffit d'écrire une nouvelle sous-classe.
// =============================================================================
#pragma once

class RegleDeVie {
public:
    virtual ~RegleDeVie() = default;

    virtual bool naitre(int voisinesVivantes) const = 0;
    virtual bool survivre(int voisinesVivantes) const = 0;
};
