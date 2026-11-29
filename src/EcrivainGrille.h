#pragma once
#include <string>
#include "Grille.h"

// Écrit une génération dans "<dossier>/generation_<n>.txt", au format du lecteur
// (0 = morte, 1 = vivante, 2 = obstacle mort, 3 = obstacle vivant).
class EcrivainGrille {
public:
    void ecrire(const Grille& grille, const std::string& dossier, int generation) const;
};
