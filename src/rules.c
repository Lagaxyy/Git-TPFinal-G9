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
#include "settings.h"

int countNeighboursAlive(Cell **grid, int row, int col)
{
    int count = 0;
    int toroidal = getSettings()->toroidal;

    /*
     * On parcourt les 8 voisines autour de la cellule :
     *   (-1,-1) (-1,0) (-1,+1)
     *   ( 0,-1)   X    ( 0,+1)
     *   (+1,-1) (+1,0) (+1,+1)
     *
     * En mode torique, les indices sortent du plateau puis sont ramenés
     * dans [0, GRID_SIZE - 1] : la grille se referme sur elle-même.
     */
    for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
            if (di == 0 && dj == 0) {
                continue;
            }

            int i = row + di;
            int j = col + dj;

            if (toroidal) {
                i = (i + GRID_SIZE) % GRID_SIZE;
                j = (j + GRID_SIZE) % GRID_SIZE;
            } else if (i < 0 || j < 0 || i >= GRID_SIZE || j >= GRID_SIZE) {
                continue;
            }

            if (grid[i][j].status == ALIVE) {
                count++;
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
    /* On calcule la génération suivante à partir d'une copie figée */
    Cell **snapshot = copyGrid(grid);
    if (snapshot == NULL) {
        return -1;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int neighbours = countNeighboursAlive(snapshot, i, j);
            grid[i][j].status = nextState(snapshot[i][j].status, neighbours);
        }
    }

    freeGrid(snapshot);
    return 0;
}
