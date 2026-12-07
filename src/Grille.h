// Grille : le plateau de cellules.
// Cellules rangées ligne par ligne dans un seul tableau.
// La case (x, y) est à l'indice y * largeur + x.
#pragma once
#include <memory>
#include <vector>
#include "Cellule.h"
#include "Position.h"
#include "Topologie.h"

class RegleDeVie;

class Grille {
public:
    // Toutes les cellules sont mortes au départ.
    Grille(int largeurGrille, int hauteurGrille, std::shared_ptr<Topologie> topologieGrille);

    int getLargeur() const;
    int getHauteur() const;

    // Erreur si la position sort de la grille.
    Cellule getCellule(Position p) const;
    void setCellule(Position p, Cellule cellule);

    // Nombre de voisines vivantes autour de p.
    int nombreVoisinesVivantes(Position p) const;

    // Écrit la génération suivante dans destination.
    // Calcul réparti entre plusieurs threads (bonus 4).
    void calculerSuivante(const RegleDeVie& regle, Grille& destination) const;

    // Vrai si les deux grilles sont pareilles.
    bool sontIdentiques(const Grille& autre) const;

private:
    // Travail d'un thread : les lignes de debut à fin.
    void calculerLignes(const RegleDeVie& regle, Grille& destination, int debut, int fin) const;

    int largeur;
    int hauteur;
    std::vector<Cellule> cellules;
    std::shared_ptr<Topologie> topologie;
};
