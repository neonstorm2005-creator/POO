// =============================================================================
// EtatObstacle.cpp
// Bonus 2 : cellules obstacles, dont l'état est figé.
// =============================================================================
#include "EtatObstacle.h"

// Liste d'initialisation : on remplit l'attribut "vivant" avec le paramètre.
// Les noms sont volontairement différents (estVivantAuDepart / vivant) pour
// éviter toute confusion entre le paramètre et l'attribut.
EtatObstacle::EtatObstacle(bool estVivantAuDepart) : vivant(estVivantAuDepart) {}

EtatPtr EtatObstacle::instance(bool vivant) {
    // Deux variables static : chacune n'est créée qu'une fois, au premier appel.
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
// Les noms des paramètres sont mis en commentaire /* */ : la signature reste
// la même que dans Etat (obligatoire pour l'override), mais le compilateur ne
// signale pas de "paramètre inutilisé" (on compile avec -Werror, ça bloquerait).
EtatPtr EtatObstacle::suivant(const RegleDeVie& /*regle*/, int /*voisinesVivantes*/) const {
    return EtatObstacle::instance(vivant);
}
