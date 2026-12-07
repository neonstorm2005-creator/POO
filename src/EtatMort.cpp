// =============================================================================
// EtatMort.cpp
// =============================================================================
#include "EtatMort.h"
// EtatVivant.h est inclus ici et pas dans le .h : EtatMort a besoin de
// connaître EtatVivant seulement pour l'implémentation de suivant().
#include "EtatVivant.h"
#include "RegleDeVie.h"

EtatPtr EtatMort::instance() {
    // Variable locale static : créée une seule fois, au premier appel, puis
    // conservée jusqu'à la fin du programme. Tous les appels suivants renvoient
    // le même objet. Depuis C++11, cette initialisation est garantie sans
    // problème même si plusieurs threads appellent la fonction en même temps.
    static EtatPtr etatPartage = std::make_shared<EtatMort>();
    return etatPartage;
}

bool EtatMort::estVivant() const {
    return false;
}

// Une cellule morte ne se pose qu'une question : "est-ce que je nais ?".
// C'est la règle qui décide, l'état se contente de choisir l'état suivant.
EtatPtr EtatMort::suivant(const RegleDeVie& regle, int voisinesVivantes) const {
    if (regle.naitre(voisinesVivantes)) {
        return EtatVivant::instance();
    }
    // On renvoie l'instance partagée plutôt que de créer un nouvel objet :
    // aucune allocation mémoire à chaque génération.
    return EtatMort::instance();
}
