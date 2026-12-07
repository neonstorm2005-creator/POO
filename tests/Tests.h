// =============================================================================
// Tests.h
// Fonctions de tests unitaires (demandées par le sujet).
// testerGrille() est paramétrée par la grille attendue et par un nombre
// d'itérations : elle vérifie l'état de la grille après ces itérations.
// Lancement : make test
//
// On n'utilise pas de bibliothèque de tests (GoogleTest, Catch2...) : de
// simples fonctions qui renvoient un nombre d'échecs suffisent ici et
// restent faciles à lire et à expliquer.
// =============================================================================
#pragma once
#include <string>
#include <vector>
#include "Grille.h"
#include "Topologie.h"

// Ce sont des fonctions libres (hors de toute classe) : elles ne font que
// piloter les classes du programme pour vérifier leur comportement.

// Fait évoluer "initiale" pendant "iterations" générations, puis compare le résultat à "attendue".
bool testerGrille(const Grille& initiale, const Grille& attendue, int iterations);

// Construit une grille à partir de lignes de chiffres, par exemple {"010", "010", "010"}.
// '0' morte, '1' vivante, '2' obstacle mort, '3' obstacle vivant.
// Bien plus lisible dans un test que d'appeler setCellule case par case :
// on "voit" la grille directement dans le code.
Grille creerGrille(const std::vector<std::string>& lignes, TypeTopologie type);

// Affiche [OK] ou [ECHEC] suivi du nom du test. Renvoie 1 si le test a échoué, 0 sinon.
// Renvoyer 0 ou 1 permet d'additionner les résultats pour compter les échecs.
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
