#include "LecteurGrille.h"
#include <fstream>
#include <stdexcept>
#include <string>

namespace {
EtatPtr etatDepuisValeur(int valeur) {
    switch (valeur) {
        case 0: return EtatMort::instance();
        case 1: return EtatVivant::instance();
        case 2: return EtatObstacle::instance(false);
        case 3: return EtatObstacle::instance(true);
        default: return nullptr;
    }
}
}  // namespace

Grille LecteurGrille::lire(const std::string& chemin, TypeTopologie type) const {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir " + chemin);
    }

    int largeur = 0;
    int hauteur = 0;
    if (!(fichier >> largeur >> hauteur) || largeur <= 0 || hauteur <= 0) {
        throw std::runtime_error("En-tête invalide dans " + chemin + " (attendu : largeur hauteur)");
    }

    Grille grille(largeur, hauteur, Topologie::creer(type, largeur, hauteur));
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            const std::string lieu = "ligne " + std::to_string(y + 1) + ", colonne " + std::to_string(x + 1);
            int valeur = 0;
            if (!(fichier >> valeur)) {
                throw std::runtime_error("Valeur manquante ou illisible (" + lieu + ") dans " + chemin);
            }
            const EtatPtr etat = etatDepuisValeur(valeur);
            if (!etat) {
                throw std::runtime_error("Valeur " + std::to_string(valeur) + " interdite (" + lieu + ")");
            }
            grille.setCellule({x, y}, Cellule(etat));
        }
    }

    int surplus = 0;
    if (fichier >> surplus) {
        throw std::runtime_error("Trop de valeurs dans " + chemin);
    }
    return grille;
}
