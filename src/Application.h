// Application : point de départ du programme.
// Vérifie les arguments, crée les objets et lance le mode choisi.
//   ./main fichier.txt --console N [--torique]
//   ./main fichier.txt --gui DELAI [--torique]
#pragma once
#include <string>
#include <vector>
#include "Topologie.h"

class Application {
public:
    // Renvoie 0 si tout va bien, 1 en cas d'erreur.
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
