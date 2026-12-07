// =============================================================================
// Position.h
// Coordonnées d'une case de la grille : x = colonne, y = ligne (0 en haut à gauche).
// C'est une simple structure de données, sans méthode.
//
// On utilise "struct" et pas "class" : en C++ la seule différence est que
// tout est public par défaut dans une struct. C'est la convention pour un
// petit groupe de données sans comportement, comme ici.
//
// Comme il n'y a pas de constructeur, on peut écrire directement
// Position p{2, 3}; ou passer {x, y} à une fonction qui attend une Position
// (initialisation par agrégat).
// =============================================================================
#pragma once

struct Position {
    int x;  // colonne (de gauche à droite)
    int y;  // ligne (de haut en bas)
};
