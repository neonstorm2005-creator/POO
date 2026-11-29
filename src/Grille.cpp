#include "Grille.h"
#include <optional>
#include <stdexcept>
#include <utility>

Grille::Grille(int largeur, int hauteur, std::shared_ptr<const Topologie> topologie)
    : largeur_(largeur),
      hauteur_(hauteur),
      cellules_(static_cast<std::size_t>(largeur) * static_cast<std::size_t>(hauteur)),
      topologie_(std::move(topologie)) {}

int Grille::largeur() const {
    return largeur_;
}

int Grille::hauteur() const {
    return hauteur_;
}

std::size_t Grille::indice(Position p) const {
    if (p.x < 0 || p.y < 0 || p.x >= largeur_ || p.y >= hauteur_) {
        throw std::out_of_range("Position hors de la grille");
    }
    return static_cast<std::size_t>(p.y) * static_cast<std::size_t>(largeur_) + static_cast<std::size_t>(p.x);
}

const Cellule& Grille::getCellule(Position p) const {
    return cellules_[indice(p)];
}

void Grille::setCellule(Position p, Cellule cellule) {
    cellules_[indice(p)] = std::move(cellule);
}

int Grille::nombreVoisinesVivantes(Position p) const {
    int compte = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) {
                continue;
            }
            std::optional<Position> voisine = topologie_->resoudre(p, dx, dy);
            if (voisine && getCellule(*voisine).estVivante()) {
                ++compte;
            }
        }
    }
    return compte;
}

void Grille::calculerSuivante(const RegleDeVie& regle, Grille& tampon) const {
    if (tampon.largeur_ != largeur_ || tampon.hauteur_ != hauteur_) {
        throw std::invalid_argument("Le tampon doit avoir les dimensions de la grille");
    }
    for (int y = 0; y < hauteur_; ++y) {
        for (int x = 0; x < largeur_; ++x) {
            const Position p{x, y};
            const int voisines = nombreVoisinesVivantes(p);
            tampon.cellules_[indice(p)] = getCellule(p).evoluer(regle, voisines);
        }
    }
}

bool Grille::sontIdentiques(const Grille& autre) const {
    if (autre.largeur_ != largeur_ || autre.hauteur_ != hauteur_) {
        return false;
    }
    for (std::size_t i = 0; i < cellules_.size(); ++i) {
        // Les états sont partagés (flyweight) : même adresse = même état.
        if (&cellules_[i].etat() != &autre.cellules_[i].etat()) {
            return false;
        }
    }
    return true;
}
