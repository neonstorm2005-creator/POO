// =============================================================================
// LecteurGrille.h
// Lit la grille de départ dans un fichier texte (format du sujet) :
//   - première ligne : nombre de lignes puis nombre de colonnes (ex. "5 10") ;
//   - puis la matrice des cellules : 0 = morte, 1 = vivante
//     (bonus obstacles : 2 = obstacle mort, 3 = obstacle vivant).
// Si le fichier est absent ou mal formé, lire() lève une std::runtime_error
// avec un message qui explique le problème.
//
// Comme EcrivainGrille, cette classe isole tout ce qui concerne le format du
// fichier : la Grille ne sait pas d'où viennent ses cellules.
// =============================================================================
#pragma once
#include <fstream>  // std::ifstream (flux de lecture depuis un fichier)
#include <string>
#include "Etat.h"
#include "Grille.h"
#include "Topologie.h"

class LecteurGrille {
public:
    // Seule méthode publique : on lui donne un chemin, elle renvoie une Grille
    // prête à l'emploi (avec la topologie demandée).
    Grille lire(const std::string& chemin, TypeTopologie type) const;

private:
    // largeur et hauteur sont passées par référence (int&) : ce sont des
    // paramètres de sortie, la méthode les remplit.
    void lireTaille(std::ifstream& fichier, int& largeur, int& hauteur) const;
    void lireCellules(std::ifstream& fichier, Grille& grille) const;
    // x et y ne servent qu'à indiquer où se trouve l'erreur dans le message.
    EtatPtr lireEtat(std::ifstream& fichier, int x, int y) const;
};
