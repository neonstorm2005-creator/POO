// Motif : forme toute faite à poser au clavier (bonus 3).
// Liste des cases vivantes à partir du coin en haut à gauche.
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

    // Motifs connus.
    static Motif planeur();      // avance en diagonale
    static Motif clignotant();   // alterne horizontal et vertical
    static Motif bloc();         // carré qui ne bouge pas
    static Motif vaisseau();     // avance à l'horizontale

    // Motif de la touche : p, c, b ou v.
    // Vide si la touche ne correspond à rien.
    static std::optional<Motif> pourLettre(char lettre);

private:
    std::string nom;
    std::vector<Position> cellules;
};
