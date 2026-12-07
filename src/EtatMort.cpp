// EtatMort : naît ou reste mort.
#include "EtatMort.h"
#include "EtatVivant.h"
#include "RegleDeVie.h"

EtatPtr EtatMort::instance() {
    static EtatPtr etatPartage = std::make_shared<EtatMort>();
    return etatPartage;
}

bool EtatMort::estVivant() const {
    return false;
}

EtatPtr EtatMort::suivant(const RegleDeVie& regle, int voisinesVivantes) const {
    if (regle.naitre(voisinesVivantes)) {
        return EtatVivant::instance();
    }
    return EtatMort::instance();
}
