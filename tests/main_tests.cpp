// =============================================================================
// main_tests.cpp
// Programme de tests (make test) : lance tous les groupes de tests et
// renvoie 0 si tout est réussi, 1 sinon.
//
// C'est un deuxième main, séparé de celui du programme : le Makefile compile
// les tests avec tout le code de src/ SAUF main.cpp, pour ne pas avoir deux
// fonctions main dans le même exécutable.
// =============================================================================
#include <iostream>
#include "Tests.h"

int main() {
    // Chaque groupe renvoie son nombre d'échecs : on les additionne tous.
    int echecs = testerRegles() + testerMotifs() + testerBords() + testerObstacles() + testerStabilite() + testerFichiers();
    echecs += testerPlacementMotifs() + testerParallelisation();
    if (echecs == 0) {
        std::cout << "\nTous les tests sont reussis.\n";
        return 0;
    }
    std::cout << "\n" << echecs << " test(s) en echec.\n";
    // Code de retour 1 : make (ou un outil d'intégration continue) voit que les tests ont échoué.
    return 1;
}
