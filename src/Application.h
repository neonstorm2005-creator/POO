// =============================================================================
// Application.h
// Point d'entrée du programme : lit les arguments, construit les objets
// (lecteur, simulation, interface) et lance le mode choisi.
//
// Utilisation :
//   ./main fichier.txt --console N [--torique]   écrit les N premières générations
//   ./main fichier.txt --gui DELAI [--torique]   fenêtre SFML, DELAI ms entre deux générations
//
// C'est un peu le "chef d'orchestre" : c'est la seule classe qui connaît à la
// fois la partie métier (Simulation, Grille...) et les interfaces (console,
// graphique). Les autres classes, elles, ne se connaissent que par des
// abstractions. On appelle parfois ça la "racine de composition".
// =============================================================================

// #pragma once : empêche que ce fichier soit inclus deux fois dans la même
// unité de compilation (sinon la classe serait déclarée deux fois -> erreur).
// C'est l'équivalent plus court des gardes #ifndef / #define / #endif.
#pragma once
#include <string>
#include <vector>
// On a besoin de Topologie.h pour connaître l'enum TypeTopologie utilisée
// dans les paramètres des méthodes ci-dessous.
#include "Topologie.h"

class Application {
public:
    // args = arguments de la ligne de commande, sans le nom du programme.
    // Renvoie 0 si tout s'est bien passé, 1 en cas d'erreur.
    // - "const std::vector<std::string>&" : on passe le vecteur par référence
    //   constante, donc sans le copier et sans pouvoir le modifier.
    // - le "const" à la fin : la méthode ne modifie pas l'objet Application.
    //   (Ici la classe n'a même aucun attribut, donc toutes ses méthodes sont const.)
    int executer(const std::vector<std::string>& args) const;

    // Tout le reste est privé : ce sont des petites étapes internes d'executer().
    // Les découper en méthodes courtes rend le code plus lisible et plus facile
    // à expliquer qu'une seule grosse fonction de 80 lignes.
private:
    // Vérifie le nombre d'arguments, le mode (--console / --gui) et l'option --torique.
    bool argumentsValides(const std::vector<std::string>& args) const;
    // Vrai si le texte ne contient que des chiffres et représente un nombre > 0.
    bool estUnNombrePositif(const std::string& texte) const;
    // Rappelle à l'utilisateur comment lancer le programme (affiché sur la sortie d'erreur).
    void afficherUsage() const;
    // Choisit le mode et rattrape les exceptions (fichier absent, mal formé...).
    int lancer(const std::vector<std::string>& args) const;
    // Mode console : écrit les générations dans des fichiers texte.
    int lancerConsole(const std::string& fichier, int iterations, TypeTopologie type) const;
    // Mode graphique : ouvre la fenêtre SFML et lui laisse la main.
    int lancerGraphique(const std::string& fichier, int delaiMs, TypeTopologie type) const;
    // Construit le nom du dossier de sortie à partir du nom du fichier d'entrée.
    std::string dossierSortie(const std::string& fichier) const;
};
