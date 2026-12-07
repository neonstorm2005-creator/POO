// EcrivainGrille : écrit une grille dans un fichier.
#include "EcrivainGrille.h"
#include <filesystem>
#include <stdexcept>

void EcrivainGrille::ecrire(const Grille& grille, const std::string& dossier, int generation) const {
    std::filesystem::create_directories(dossier);  // crée le dossier s'il manque
    std::string chemin = dossier + "/generation_" + std::to_string(generation) + ".txt";
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("impossible d'écrire le fichier " + chemin);
    }
    fichier << grille.getHauteur() << " " << grille.getLargeur() << "\n";
    for (int y = 0; y < grille.getHauteur(); y++) {
        ecrireLigne(fichier, grille, y);
    }
}

void EcrivainGrille::ecrireLigne(std::ofstream& fichier, const Grille& grille, int y) const {
    for (int x = 0; x < grille.getLargeur(); x++) {
        if (x > 0) {
            fichier << " ";
        }
        fichier << valeurCellule(grille.getCellule({x, y}));
    }
    fichier << "\n";
}

// 3 obstacle vivant, 2 obstacle mort, 1 vivante, 0 morte.
int EcrivainGrille::valeurCellule(const Cellule& cellule) const {
    if (cellule.estObstacle() && cellule.estVivante()) {
        return 3;
    }
    if (cellule.estObstacle()) {
        return 2;
    }
    if (cellule.estVivante()) {
        return 1;
    }
    return 0;
}
