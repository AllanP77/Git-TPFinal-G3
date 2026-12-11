/*
 * Game of Life — règles du jeu
 *
 * Règles de Conway :
 *  - une cellule morte avec exactement 3 voisines vivantes devient vivante ;
 *  - une cellule vivante avec 2 ou 3 voisines vivantes reste vivante ;
 *  - dans tous les autres cas, la cellule meurt (ou reste morte).
 */

#include <stddef.h>
#include "rules.h"

int countNeighboursAlive(Cell **grid, int row, int col)
{
    int count = 0;

    for (int i = row - 1; i <= row + 1; i++) {
        for (int j = col - 1; j <= col + 1; j++) {
            /* AJOUT : on ignore la cellule elle-même */
            if (i == row && j == col) continue; 

            if (i >= 0 && j >= 0 && i < GRID_SIZE && j < GRID_SIZE) {
                if (grid[i][j].status == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

int nextState(int status, int neighboursAlive)
{
    if (status == DEAD && neighboursAlive == 3) {
        return ALIVE;
    }
    if (status == ALIVE && (neighboursAlive == 2 || neighboursAlive == 3)) {
        return ALIVE;
    }
    return DEAD;
}

int nextGeneration(Cell **grid)
{
    /* 1. On crée une grille temporaire pour stocker le résultat */
    Cell **nextGrid = createEmptyGrid();
    if (nextGrid == NULL) {
        return -1;
    }

    /* 2. On calcule la génération suivante sans écraser la grille actuelle */
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int neighbours = countNeighboursAlive(grid, i, j);
            nextGrid[i][j].status = nextState(grid[i][j].status, neighbours);
        }
    }

    /* 3. On copie le résultat dans la grille d'origine */
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = nextGrid[i][j];
        }
    }

    /* 4. On libère la grille temporaire */
    freeGrid(nextGrid);
    return 0;
}
