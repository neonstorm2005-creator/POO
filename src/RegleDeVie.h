// RegleDeVie : classe abstraite pour une règle du jeu.
// Une nouvelle règle = une nouvelle sous-classe.
#pragma once

class RegleDeVie {
public:
    virtual ~RegleDeVie() = default;

    // Une cellule morte devient-elle vivante ?
    virtual bool naitre(int voisinesVivantes) const = 0;
    // Une cellule vivante le reste-t-elle ?
    virtual bool survivre(int voisinesVivantes) const = 0;
};
