/*
 * Game of Life — gestion mémoire de la grille
 */

#include <stdlib.h>
#include "grid.h"
#include "settings.h"

Cell **createEmptyGrid(void)
{
    Cell **grid = malloc(sizeof(Cell *) * GRID_SIZE);
    if (grid == NULL) {
        return NULL;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        grid[i] = malloc(sizeof(Cell) * GRID_SIZE);
        if (grid[i] == NULL) {
            /* On libère les lignes déjà allouées avant d'abandonner */
            for (int j = i - 1; j >= 0; j--) {
                free(grid[j]);
            }
            free(grid);
            return NULL;
        }
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].status = DEAD;
        }
    }
    return grid;
}

Cell **createRandomGrid(void)
{
    return createRandomGridWithDensity(DEFAULT_DENSITY);
}

Cell **createRandomGridWithDensity(int percent)
{
    if (percent < 0) {
        percent = 0;
    }
    if (percent > 100) {
        percent = 100;
    }

    Cell **grid = createEmptyGrid();
    if (grid == NULL) {
        return NULL;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].status = (rand() % 100 < percent) ? ALIVE : DEAD;
        }
    }
    return grid;
}

Cell **copyGrid(Cell **source)
{
    Cell **copy = createEmptyGrid();
    if (copy == NULL) {
        return NULL;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            copy[i][j] = source[i][j];
        }
    }
    return copy;
}

void freeGrid(Cell **grid)
{
    if (grid == NULL) {
        return;
    }
    for (int i = 0; i < GRID_SIZE; i++) {
        free(grid[i]);
    }
    free(grid);
}

int countAliveCells(Cell **grid)
{
    int count = 0;

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].status == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

int gridsAreEqual(Cell **a, Cell **b)
{
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (a[i][j].status != b[i][j].status) {
                return 0;
            }
        }
    }
    return 1;
}
