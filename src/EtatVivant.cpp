// =============================================================================
// EtatVivant.cpp
// =============================================================================
#include "EtatVivant.h"
#include "EtatMort.h"
#include "RegleDeVie.h"

EtatPtr EtatVivant::instance() {
    // Variable static : elle n'est créée qu'au premier appel, puis réutilisée.
    // Résultat : un seul objet EtatVivant pour tout le programme, même avec
    // une grille de 1000 x 1000 cellules.
    static EtatPtr etatPartage = std::make_shared<EtatVivant>();
    return etatPartage;
}

bool EtatVivant::estVivant() const {
    return true;
}

// Pendant de EtatMort::suivant() : une cellule vivante se demande seulement
// "est-ce que je survis ?". Si oui elle reste vivante, sinon elle meurt.
EtatPtr EtatVivant::suivant(const RegleDeVie& regle, int voisinesVivantes) const {
    if (regle.survivre(voisinesVivantes)) {
        return EtatVivant::instance();
    }
    return EtatMort::instance();
}
