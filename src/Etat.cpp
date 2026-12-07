// =============================================================================
// Etat.cpp
// Seule implémentation de la classe abstraite : la valeur par défaut de
// estObstacle(). Les autres méthodes sont virtuelles pures, donc sans corps ici.
// =============================================================================
#include "Etat.h"

// Le mot-clé "virtual" ne se répète pas dans le .cpp : il n'apparaît que dans la déclaration.
bool Etat::estObstacle() const {
    return false;
}
