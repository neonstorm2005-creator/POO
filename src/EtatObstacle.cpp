#include "EtatObstacle.h"

EtatObstacle::EtatObstacle(bool estVivantAuDepart) : vivant(estVivantAuDepart) {}

EtatPtr EtatObstacle::instance(bool vivant) {
    static EtatPtr obstacleVivant = std::make_shared<EtatObstacle>(true);
    static EtatPtr obstacleMort = std::make_shared<EtatObstacle>(false);
    if (vivant) {
        return obstacleVivant;
    }
    return obstacleMort;
}

bool EtatObstacle::estVivant() const {
    return vivant;
}

bool EtatObstacle::estObstacle() const {
    return true;
}

// La règle et le nombre de voisines ne servent pas : l'obstacle ne change jamais.
EtatPtr EtatObstacle::suivant(const RegleDeVie& /*regle*/, int /*voisinesVivantes*/) const {
    return EtatObstacle::instance(vivant);
}
