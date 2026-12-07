// Point d'entrée : transmet les arguments à Application.
// Exemple : ./main examples/glider.txt --console 10
#include <string>
#include <vector>
#include "src/Application.h"

int main(int argc, char* argv[]) {
    std::vector<std::string> args;
    for (int i = 1; i < argc; i++) {  // on saute le nom du programme
        args.push_back(argv[i]);
    }
    Application application;
    return application.executer(args);
}
