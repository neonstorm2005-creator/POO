// =============================================================================
// Application.h
// Point d'entrée du programme : lit les arguments, construit les objets
// (lecteur, simulation, interface) et lance le mode choisi.
//
// Utilisation :
//   ./main fichier.txt --console N [--torique]   écrit les N premières générations
//   ./main fichier.txt --gui DELAI [--torique]   fenêtre SFML, DELAI ms entre deux générations
// =============================================================================
#pragma once
#include <string>
#include <vector>
#include "Topologie.h"

class Application {
public:
    // args = arguments de la ligne de commande, sans le nom du programme.
    // Renvoie 0 si tout s'est bien passé, 1 en cas d'erreur.
    int executer(const std::vector<std::string>& args) const;

private:
    bool argumentsValides(const std::vector<std::string>& args) const;
    bool estUnNombrePositif(const std::string& texte) const;
    void afficherUsage() const;
    int lancer(const std::vector<std::string>& args) const;
    int lancerConsole(const std::string& fichier, int iterations, TypeTopologie type) const;
    int lancerGraphique(const std::string& fichier, int delaiMs, TypeTopologie type) const;
    std::string dossierSortie(const std::string& fichier) const;
};
