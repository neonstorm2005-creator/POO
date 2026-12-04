// =============================================================================
// Grille.h
// Plateau de largeur x hauteur cellules.
// Les cellules sont rangées dans un vector "à plat", ligne par ligne :
// la case (x, y) se trouve à l'indice y * largeur + x.
// La grille connaît sa topologie pour trouver les voisines d'une case.
// =============================================================================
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

    // Lèvent std::out_of_range si la position est en dehors de la grille.
    Cellule getCellule(Position p) const;
    void setCellule(Position p, Cellule cellule);

    // Nombre de voisines vivantes de p parmi les 8 cases autour.
    int nombreVoisinesVivantes(Position p) const;

    // Calcule la génération suivante et l'écrit dans destination (le tampon).
    // Cette grille n'est pas modifiée : on ne lit jamais une case déjà mise à jour.
    // Bonus 4 : le calcul est réparti entre plusieurs threads (une bande de lignes chacun).
    void calculerSuivante(const RegleDeVie& regle, Grille& destination) const;

    // Vrai si les deux grilles ont la même taille et les mêmes cellules.
    bool sontIdentiques(const Grille& autre) const;

private:
    // Calcule les lignes de debut (incluse) à fin (exclue) : c'est le travail d'un thread.
    void calculerLignes(const RegleDeVie& regle, Grille& destination, int debut, int fin) const;

    int largeur;
    int hauteur;
    std::vector<Cellule> cellules;
    std::shared_ptr<Topologie> topologie;
};
