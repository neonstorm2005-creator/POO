// =============================================================================
// EcrivainGrille.cpp
// Écriture d'une génération dans un fichier texte, au format du sujet.
// =============================================================================
#include "EcrivainGrille.h"
#include <filesystem>  // création des dossiers
#include <stdexcept>   // std::runtime_error

void EcrivainGrille::ecrire(const Grille& grille, const std::string& dossier, int generation) const {
    // create_directories ne fait rien si le dossier existe déjà : on peut donc
    // l'appeler à chaque génération sans se poser de question.
    std::filesystem::create_directories(dossier);  // fonction de la bibliothèque standard (C++17)
    // std::to_string convertit l'entier en texte pour pouvoir le concaténer.
    std::string chemin = dossier + "/generation_" + std::to_string(generation) + ".txt";
    // Ouvrir le fichier en écriture. S'il existe déjà, il est écrasé.
    std::ofstream fichier(chemin);
    // Un flux s'utilise comme un booléen : faux si l'ouverture a échoué
    // (droits insuffisants, disque plein...). On le signale par une exception.
    if (!fichier) {
        throw std::runtime_error("impossible d'écrire le fichier " + chemin);
    }
    // Même format que l'entrée : d'abord lignes (hauteur), puis colonnes (largeur).
    // Comme ça, un fichier de sortie peut être relu par le programme.
    fichier << grille.getHauteur() << " " << grille.getLargeur() << "\n";
    for (int y = 0; y < grille.getHauteur(); y++) {
        ecrireLigne(fichier, grille, y);
    }
    // Pas besoin d'appeler fichier.close() : le destructeur de ofstream ferme
    // le fichier automatiquement en sortant de la fonction (principe RAII).
}

void EcrivainGrille::ecrireLigne(std::ofstream& fichier, const Grille& grille, int y) const {
    for (int x = 0; x < grille.getLargeur(); x++) {
        // Un espace AVANT chaque valeur sauf la première : on évite ainsi
        // d'avoir un espace en trop en fin de ligne.
        if (x > 0) {
            fichier << " ";
        }
        // {x, y} construit une Position directement (initialisation par accolades).
        fichier << valeurCellule(grille.getCellule({x, y}));
    }
    fichier << "\n";
}

int EcrivainGrille::valeurCellule(const Cellule& cellule) const {
    // L'ordre des tests compte : on regarde d'abord le cas le plus précis
    // (obstacle ET vivant), puis on élargit. Chaque return quitte la fonction,
    // donc pas besoin de "else".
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
