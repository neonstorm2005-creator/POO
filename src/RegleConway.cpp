// RegleConway : naissance avec 3, survie avec 2 ou 3.
#include "RegleConway.h"

bool RegleConway::naitre(int voisinesVivantes) const {
    return voisinesVivantes == 3;
}

bool RegleConway::survivre(int voisinesVivantes) const {
    return voisinesVivantes == 2 || voisinesVivantes == 3;
}
