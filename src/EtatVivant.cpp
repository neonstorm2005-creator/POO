// EtatVivant : survit ou meurt.
#include "EtatVivant.h"
#include "EtatMort.h"
#include "RegleDeVie.h"

EtatPtr EtatVivant::instance() {
    // Créé au premier appel, puis réutilisé.
    static EtatPtr etatPartage = std::make_shared<EtatVivant>();
    return etatPartage;
}

bool EtatVivant::estVivant() const {
    return true;
}

EtatPtr EtatVivant::suivant(const RegleDeVie& regle, int voisinesVivantes) const {
    if (regle.survivre(voisinesVivantes)) {
        return EtatVivant::instance();
    }
    return EtatMort::instance();
}
