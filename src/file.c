#include <stdio.h>
#include <string.h>
#include "file.h"

int saveGrid(Cell **grid, const char *name)
{
    if (grid == NULL || name == NULL || name[0] == '\0') {
        return -1;
    }

    char path[512];
    int length = snprintf(path, sizeof(path), "%s/%s.txt", SAVE_DIRECTORY, name);

    if (length < 0 || (size_t) length >= sizeof(path)) {
        return -1;
    }

    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return -1;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            char symbol = grid[i][j].status == ALIVE ? FILE_SYMBOL_ALIVE : FILE_SYMBOL_DEAD;
            if (fputc(symbol, file) == EOF) {
                fclose(file);
                return -1;
            }
        }
        if (fputc('\n', file) == EOF) {
            fclose(file);
            return -1;
        }
    }

    if (fclose(file) != 0) {
        return -1;
    }
    return 0;
}

static int loadLine(FILE *file, Cell **grid, int row)
{
    for (int column = 0; column < GRID_SIZE; column++) {
        int character = fgetc(file);
        if (character == FILE_SYMBOL_ALIVE) {
            grid[row][column].status = ALIVE;
        } else if (character == FILE_SYMBOL_DEAD) {
            grid[row][column].status = DEAD;
        } else {
            return -1;
        }
    }

    int character = fgetc(file);
    if (character == '\r') {
        character = fgetc(file);
    }
    if (character == '\n') {
        return 0;
    }
    if (character == EOF && row == GRID_SIZE - 1 && !ferror(file)) {
        return 0;
    }
    return -1;
}

Cell **loadGrid(const char *path)
{
    if (path == NULL || path[0] == '\0') {
        return NULL;
    }

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return NULL;
    }

    Cell **grid = createEmptyGrid();
    if (grid == NULL) {
        fclose(file);
        return NULL;
    }

    for (int row = 0; row < GRID_SIZE; row++) {
        if (loadLine(file, grid, row) != 0) {
            freeGrid(grid);
            fclose(file);
            return NULL;
        }
    }

    int extra = fgetc(file);
    if (extra != EOF || ferror(file)) {
        freeGrid(grid);
        fclose(file);
        return NULL;
    }

    fclose(file);
    return grid;
}
