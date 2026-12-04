#include "Grille.h"
#include <algorithm>
#include <stdexcept>
#include <thread>
#include "RegleDeVie.h"

Grille::Grille(int largeurGrille, int hauteurGrille, std::shared_ptr<Topologie> topologieGrille)
    : largeur(largeurGrille), hauteur(hauteurGrille), cellules(largeurGrille * hauteurGrille), topologie(topologieGrille) {}

int Grille::getLargeur() const {
    return largeur;
}

int Grille::getHauteur() const {
    return hauteur;
}

Cellule Grille::getCellule(Position p) const {
    if (p.x < 0 || p.x >= largeur || p.y < 0 || p.y >= hauteur) {
        throw std::out_of_range("Position en dehors de la grille");
    }
    return cellules[p.y * largeur + p.x];
}

void Grille::setCellule(Position p, Cellule cellule) {
    if (p.x < 0 || p.x >= largeur || p.y < 0 || p.y >= hauteur) {
        throw std::out_of_range("Position en dehors de la grille");
    }
    cellules[p.y * largeur + p.x] = cellule;
}

int Grille::nombreVoisinesVivantes(Position p) const {
    int nombre = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            std::optional<Position> voisine = topologie->resoudre(p, dx, dy);
            // (dx, dy) = (0, 0) est la cellule elle-même : ce n'est pas une voisine.
            if ((dx != 0 || dy != 0) && voisine.has_value() && getCellule(voisine.value()).estVivante()) {
                nombre++;
            }
        }
    }
    return nombre;
}

void Grille::calculerSuivante(const RegleDeVie& regle, Grille& destination) const {
    // Bonus 4 : on découpe la grille en bandes de lignes, une par thread (un thread par cœur du processeur).
    // Chaque thread écrit des cases différentes de destination : les threads ne se gênent pas.
    int nombreThreads = std::max(1, std::min(hauteur, static_cast<int>(std::thread::hardware_concurrency())));
    int lignesParBande = (hauteur + nombreThreads - 1) / nombreThreads;  // division arrondie au-dessus
    std::vector<std::thread> threads;
    for (int debut = 0; debut < hauteur; debut += lignesParBande) {
        int fin = std::min(debut + lignesParBande, hauteur);
        threads.emplace_back([this, &regle, &destination, debut, fin]() { calculerLignes(regle, destination, debut, fin); });
    }
    for (std::thread& thread : threads) {
        thread.join();  // on attend que chaque thread ait fini sa bande
    }
}

void Grille::calculerLignes(const RegleDeVie& regle, Grille& destination, int debut, int fin) const {
    for (int y = debut; y < fin; y++) {
        for (int x = 0; x < largeur; x++) {
            Cellule cellule = getCellule({x, y});
            int voisines = 0;
            if (!cellule.estObstacle()) {  // un obstacle garde son état : inutile de compter ses voisines
                voisines = nombreVoisinesVivantes({x, y});
            }
            destination.setCellule({x, y}, cellule.evoluer(regle, voisines));
        }
    }
}

bool Grille::sontIdentiques(const Grille& autre) const {
    if (largeur != autre.largeur || hauteur != autre.hauteur) {
        return false;
    }
    for (size_t i = 0; i < cellules.size(); i++) {
        // Deux cellules sont identiques si elles sont toutes les deux vivantes (ou mortes)
        // et toutes les deux obstacles (ou non).
        if (cellules[i].estVivante() != autre.cellules[i].estVivante() || cellules[i].estObstacle() != autre.cellules[i].estObstacle()) {
            return false;
        }
    }
    return true;
}
