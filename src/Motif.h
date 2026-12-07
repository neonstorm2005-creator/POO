// =============================================================================
// Motif.h
// Bonus 3 : une construction toute faite (planeur, clignotant...) que l'on
// pose sur la grille pendant la simulation, avec une touche du clavier.
// Un motif est une liste de cases vivantes, données par rapport à son coin
// en haut à gauche (0, 0).
//
// Un Motif ne dépend ni de la Grille ni de SFML : ce n'est qu'une liste de
// positions. C'est la Simulation qui le pose, et l'interface graphique qui
// choisit lequel poser selon la touche.
// =============================================================================
#pragma once
#include <optional>  // std::optional (C++17) : "une valeur, ou rien"
#include <string>
#include <vector>
#include "Position.h"

class Motif {
public:
    // Les paramètres sont pris par valeur puis "déplacés" dans les attributs
    // (voir std::move dans Motif.cpp) : c'est la façon moderne et efficace de
    // stocker une chaîne ou un vector reçu en paramètre.
    Motif(std::string nomMotif, std::vector<Position> casesVivantes);

    // Ces accesseurs renvoient une référence constante : l'appelant peut lire
    // le nom ou les cases sans les copier, mais sans pouvoir les modifier.
    const std::string& getNom() const;
    const std::vector<Position>& getCellules() const;

    // Motifs connus du jeu de la vie (méthodes de classe : pas besoin d'objet pour les appeler).
    // Ce sont des petites "fabriques" : chacune construit et renvoie un Motif prêt à l'emploi.
    static Motif planeur();      // se déplace en diagonale
    static Motif clignotant();   // oscille entre horizontal et vertical
    static Motif bloc();         // carré 2 x 2 qui ne bouge jamais
    static Motif vaisseau();     // vaisseau léger : se déplace horizontalement

    // Motif associé à une touche : p planeur, c clignotant, b bloc, v vaisseau (majuscule ou minuscule).
    // Renvoie un optional vide si la lettre ne correspond à aucun motif.
    // On utilise optional plutôt qu'un pointeur nul ou une exception : ne rien
    // trouver est un cas normal (l'utilisateur a tapé une autre lettre), pas une erreur.
    static std::optional<Motif> pourLettre(char lettre);

private:
    std::string nom;
    std::vector<Position> cellules;
};
