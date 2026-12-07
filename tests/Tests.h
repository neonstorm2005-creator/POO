// Tests : fonctions de tests unitaires.
// Lancement : make test
#pragma once
#include <string>
#include <vector>
#include "Grille.h"
#include "Topologie.h"

// Fait évoluer "initiale" puis compare le résultat à "attendue".
bool testerGrille(const Grille& initiale, const Grille& attendue, int iterations);

// Crée une grille à partir de lignes de chiffres.
// '0' morte, '1' vivante, '2' obstacle mort, '3' obstacle vivant.
Grille creerGrille(const std::vector<std::string>& lignes, TypeTopologie type);

// Affiche [OK] ou [ECHEC]. Renvoie 1 en cas d'échec.
int afficherResultat(const std::string& nom, bool reussi);

// Groupes de tests : chacun renvoie son nombre d'échecs.
int testerRegles();
int testerMotifs();
int testerBords();
int testerObstacles();
int testerStabilite();
int testerFichiers();
int testerPlacementMotifs();   // bonus 3
int testerParallelisation();   // bonus 4
