// =============================================================================
// RegleDeVie.h
// Classe abstraite : une règle du jeu de la vie.
// Elle répond à deux questions à partir du nombre de voisines vivantes :
//   - naitre()   : une cellule morte devient-elle vivante ?
//   - survivre() : une cellule vivante reste-t-elle vivante ?
// Pour changer de règle, il suffit d'écrire une nouvelle sous-classe.
//
// C'est le patron "Strategy" : la règle est un objet interchangeable, donné
// à la Simulation. Le sujet demandait une hiérarchie indépendante pour les
// règles "dont le comportement pourra être redéfini à l'avenir" : c'est elle.
// Par exemple, la variante HighLife (naissance avec 3 ou 6 voisines) ne
// demanderait qu'une classe RegleHighLife de quelques lignes, sans rien
// modifier d'autre dans le projet.
// =============================================================================
#pragma once

class RegleDeVie {
public:
    // Destructeur virtuel : la règle est manipulée via un shared_ptr<RegleDeVie>,
    // il faut donc que la destruction appelle bien le destructeur de la classe fille.
    virtual ~RegleDeVie() = default;

    // Deux méthodes virtuelles pures (= 0) : classe abstraite, impossible à instancier.
    // Elles sont const : une règle ne change pas en cours de partie, et ça
    // permet de l'utiliser depuis plusieurs threads sans risque.
    virtual bool naitre(int voisinesVivantes) const = 0;
    virtual bool survivre(int voisinesVivantes) const = 0;
};
