#ifndef DISPLAY_H
#define DISPLAY_H

#include "grid.h"

/* Affiche le numéro de génération puis la grille. */
void printGrid(Cell **grid, int generation);

/* Affiche le menu principal. */
void printMenu(void);

/* Affiche le sous-menu des paramètres. */
void printSettingsMenu(void);

/* Pose une question et lit un entier au clavier (redemande tant que la saisie est invalide). */
int askInt(const char *question);

/* Pose une question et lit un caractère au clavier (redemande si la saisie est vide).
 * Retourne '\0' en cas de fin d'entrée. */
char askChar(const char *question);

#endif
