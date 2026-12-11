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
