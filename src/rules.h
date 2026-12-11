#ifndef RULES_H
#define RULES_H

#include "grid.h"

/* Nombre de voisines vivantes de la cellule (row, col), parmi ses 8 voisines. */
int countNeighboursAlive(Cell **grid, int row, int col);

/* État suivant d'une cellule selon les règles de Conway. */
int nextState(int status, int neighboursAlive);

/* Fait avancer la grille d'une génération. Retourne 0 si OK, -1 si erreur mémoire. */
int nextGeneration(Cell **grid);

#endif
