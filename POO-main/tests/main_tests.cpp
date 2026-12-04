// =============================================================================
// main_tests.cpp
// Programme de tests (make test) : lance tous les groupes de tests et
// renvoie 0 si tout est réussi, 1 sinon.
// =============================================================================
#include <iostream>
#include "Tests.h"

int main() {
    int echecs = testerRegles() + testerMotifs() + testerBords() + testerObstacles() + testerStabilite() + testerFichiers();
    echecs += testerPlacementMotifs() + testerParallelisation();
    if (echecs == 0) {
        std::cout << "\nTous les tests sont reussis.\n";
        return 0;
    }
    std::cout << "\n" << echecs << " test(s) en echec.\n";
    return 1;
}
