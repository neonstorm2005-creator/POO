#include "EcrivainGrille.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace {
int valeurCellule(const Cellule& cellule) {
    if (cellule.estObstacle()) {
        return cellule.estVivante() ? 3 : 2;
    }
    return cellule.estVivante() ? 1 : 0;
}
}  // namespace

void EcrivainGrille::ecrire(const Grille& grille, const std::string& dossier, int generation) const {
    std::filesystem::create_directories(dossier);
    const std::string chemin = dossier + "/generation_" + std::to_string(generation) + ".txt";

    std::ofstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'écrire " + chemin);
    }

    fichier << grille.largeur() << ' ' << grille.hauteur() << '\n';
    for (int y = 0; y < grille.hauteur(); ++y) {
        for (int x = 0; x < grille.largeur(); ++x) {
            if (x > 0) {
                fichier << ' ';
            }
            fichier << valeurCellule(grille.getCellule({x, y}));
        }
        fichier << '\n';
    }
    if (!fichier) {
        throw std::runtime_error("Erreur d'écriture dans " + chemin);
    }
}
