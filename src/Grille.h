// =============================================================================
// Grille.h
// Plateau de largeur x hauteur cellules.
// Les cellules sont rangées dans un vector "à plat", ligne par ligne :
// la case (x, y) se trouve à l'indice y * largeur + x.
// La grille connaît sa topologie pour trouver les voisines d'une case.
//
// Pourquoi un vector à une dimension plutôt qu'un vector<vector<Cellule>> ?
// Toutes les cellules sont côte à côte en mémoire, en un seul bloc : c'est
// plus rapide à parcourir (meilleure utilisation du cache du processeur) et
// il n'y a qu'une seule allocation au lieu d'une par ligne.
//
// Exemple pour une grille de largeur 4 :
//   (0,0) (1,0) (2,0) (3,0) | (0,1) (1,1) ...
//   indice 0  1  2  3       |  4     5   ...    -> (1,1) = 1 * 4 + 1 = 5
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
    // La topologie est reçue de l'extérieur (injection de dépendance) : la
    // Grille ne décide pas elle-même si elle est plane ou torique.
    Grille(int largeurGrille, int hauteurGrille, std::shared_ptr<Topologie> topologieGrille);

    // Accesseurs (getters) : on lit les dimensions sans pouvoir les modifier
    // de l'extérieur. Les attributs restent privés (encapsulation).
    int getLargeur() const;
    int getHauteur() const;

    // Lèvent std::out_of_range si la position est en dehors de la grille.
    // getCellule renvoie une copie de la cellule (c'est léger : un seul shared_ptr).
    Cellule getCellule(Position p) const;
    void setCellule(Position p, Cellule cellule);

    // Nombre de voisines vivantes de p parmi les 8 cases autour.
    int nombreVoisinesVivantes(Position p) const;

    // Calcule la génération suivante et l'écrit dans destination (le tampon).
    // Cette grille n'est pas modifiée : on ne lit jamais une case déjà mise à jour.
    // Bonus 4 : le calcul est réparti entre plusieurs threads (une bande de lignes chacun).
    // "Grille& destination" (référence non const) : c'est un paramètre de
    // sortie, la méthode écrit dedans.
    void calculerSuivante(const RegleDeVie& regle, Grille& destination) const;

    // Vrai si les deux grilles ont la même taille et les mêmes cellules.
    bool sontIdentiques(const Grille& autre) const;

private:
    // Calcule les lignes de debut (incluse) à fin (exclue) : c'est le travail d'un thread.
    void calculerLignes(const RegleDeVie& regle, Grille& destination, int debut, int fin) const;

    int largeur;
    int hauteur;
    std::vector<Cellule> cellules;
    // shared_ptr : la grille et sa copie (le tampon de la Simulation) peuvent
    // partager la même topologie sans la dupliquer.
    std::shared_ptr<Topologie> topologie;
};
