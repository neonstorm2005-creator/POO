#pragma once
#include <string>
#include "Topologie.h"

// Point d'entrée logique : lit les arguments et lance le mode choisi.
// Usage : main fichier.txt --console N [--torique]
//         main fichier.txt --gui delai_ms [--torique]
class Application {
public:
    int executer(int argc, char* argv[]) const;

private:
    struct Parametres {
        std::string fichier;
        bool modeConsole = true;
        int valeur = 0;  // N générations (console) ou délai en ms (graphique)
        TypeTopologie topologie = TypeTopologie::Plane;
    };

    static bool lireParametres(int argc, char* argv[], Parametres& parametres);
    static void afficherUsage();
    static std::string dossierSortie(const std::string& fichier);
    static int lancerConsole(const Parametres& parametres);
    static int lancerGraphique(const Parametres& parametres);
};
