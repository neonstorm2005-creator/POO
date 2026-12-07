// =============================================================================
// EtatMort.h
// Cellule morte : elle naît ou reste morte selon RegleDeVie::naitre().
// =============================================================================
#pragma once
#include "Etat.h"

// ": public Etat" : héritage public, un EtatMort EST un Etat.
// On peut donc le ranger dans un EtatPtr (pointeur vers Etat).
class EtatMort : public Etat {
public:
    // Renvoie l'état mort partagé par toutes les cellules (créé une seule fois).
    // static : la méthode appartient à la classe, pas à un objet. On l'appelle
    // avec EtatMort::instance(), sans avoir besoin d'un EtatMort sous la main.
    static EtatPtr instance();

    // override : on dit explicitement qu'on redéfinit une méthode virtuelle
    // d'Etat. Si on se trompe dans la signature (oubli du const par exemple),
    // le compilateur refuse au lieu de créer silencieusement une autre méthode.
    bool estVivant() const override;
    EtatPtr suivant(const RegleDeVie& regle, int voisinesVivantes) const override;
};
