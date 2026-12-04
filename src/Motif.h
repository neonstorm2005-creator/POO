// =============================================================================
// Motif.h
// Bonus 3 : une construction toute faite (planeur, clignotant...) que l'on
// pose sur la grille pendant la simulation, avec une touche du clavier.
// Un motif est une liste de cases vivantes, données par rapport à son coin
// en haut à gauche (0, 0).
// =============================================================================
#pragma once
#include <optional>
#include <string>
#include <vector>
#include "Position.h"

class Motif {
public:
    Motif(std::string nomMotif, std::vector<Position> casesVivantes);

    const std::string& getNom() const;
    const std::vector<Position>& getCellules() const;

    // Motifs connus du jeu de la vie (méthodes de classe : pas besoin d'objet pour les appeler).
    static Motif planeur();      // se déplace en diagonale
    static Motif clignotant();   // oscille entre horizontal et vertical
    static Motif bloc();         // carré 2 x 2 qui ne bouge jamais
    static Motif vaisseau();     // vaisseau léger : se déplace horizontalement

    // Motif associé à une touche : p planeur, c clignotant, b bloc, v vaisseau (majuscule ou minuscule).
    // Renvoie un optional vide si la lettre ne correspond à aucun motif.
    static std::optional<Motif> pourLettre(char lettre);

private:
    std::string nom;
    std::vector<Position> cellules;
};
