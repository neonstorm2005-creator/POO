// =============================================================================
// main.cpp
// Point d'entrée : on range les arguments de la ligne de commande dans un
// vector<string> (sans le nom du programme) et on les donne à Application.
// Exemple : ./main examples/glider.txt --console 10
// =============================================================================
#include <string>
#include <vector>
#include "src/Application.h"

int main(int argc, char* argv[]) {
    std::vector<std::string> args;
    for (int i = 1; i < argc; i++) {
        args.push_back(argv[i]);
    }
    Application application;
    return application.executer(args);
}
