// =============================================================================
// RegleConway.cpp
// Les règles du sujet, traduites telles quelles. On renvoie directement le
// résultat de la comparaison (qui est déjà un bool) : pas besoin d'écrire
// if (...) return true; else return false;
// =============================================================================
#include "RegleConway.h"

// "Une cellule morte possédant exactement trois voisines vivantes devient vivante."
bool RegleConway::naitre(int voisinesVivantes) const {
    return voisinesVivantes == 3;
}

// "Une cellule vivante possédant deux ou trois voisines vivantes reste vivante, sinon elle meurt."
bool RegleConway::survivre(int voisinesVivantes) const {
    return voisinesVivantes == 2 || voisinesVivantes == 3;
}
