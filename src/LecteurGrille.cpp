// LecteurGrille : lit le fichier et vérifie son format.
#include "LecteurGrille.h"
#include <stdexcept>
#include "EtatMort.h"
#include "EtatObstacle.h"
#include "EtatVivant.h"

Grille LecteurGrille::lire(const std::string& chemin, TypeTopologie type) const {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("impossible d'ouvrir le fichier " + chemin);
    }
    int largeur = 0;
    int hauteur = 0;
    lireTaille(fichier, largeur, hauteur);
    Grille grille(largeur, hauteur, Topologie::creer(type, largeur, hauteur));
    lireCellules(fichier, grille);
    return grille;
}

void LecteurGrille::lireTaille(std::ifstream& fichier, int& largeur, int& hauteur) const {
    // D'abord les lignes, puis les colonnes.
    fichier >> hauteur >> largeur;
    if (fichier.fail() || hauteur <= 0 || largeur <= 0) {
        throw std::runtime_error("première ligne invalide (attendu : lignes colonnes)");
    }
}

void LecteurGrille::lireCellules(std::ifstream& fichier, Grille& grille) const {
    for (int y = 0; y < grille.getHauteur(); y++) {
        for (int x = 0; x < grille.getLargeur(); x++) {
            grille.setCellule({x, y}, Cellule(lireEtat(fichier, x, y)));
        }
    }
    int valeurEnTrop = 0;
    if (fichier >> valeurEnTrop) {  // il ne doit rien rester
        throw std::runtime_error("le fichier contient plus de valeurs que la taille annoncée");
    }
}

EtatPtr LecteurGrille::lireEtat(std::ifstream& fichier, int x, int y) const {
    int valeur = -1;
    if (!(fichier >> valeur) || valeur < 0 || valeur > 3) {
        throw std::runtime_error("valeur manquante ou invalide ligne " + std::to_string(y + 2) + ", colonne " + std::to_string(x + 1));
    }
    switch (valeur) {
        case 1: return EtatVivant::instance();
        case 2: return EtatObstacle::instance(false);
        case 3: return EtatObstacle::instance(true);
        default: return EtatMort::instance();
    }
}
