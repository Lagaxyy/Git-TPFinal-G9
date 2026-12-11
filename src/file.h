#ifndef FILE_H
#define FILE_H

#include "grid.h"

#define SAVE_DIRECTORY "saves"
#define FILE_SYMBOL_ALIVE 'X'
#define FILE_SYMBOL_DEAD '.'

int saveGrid(Cell **grid, const char *name);
Cell **loadGrid(const char *path);

#endif
