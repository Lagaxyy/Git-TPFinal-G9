/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"
#include "file.h"

int main(void)
{
    srand((unsigned int) time(NULL));

    Cell **grid = createRandomGrid();
    if (grid == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return EXIT_FAILURE;
    }

    int generation = 0;
    int option = -1;

    printGrid(grid, generation);

    while (option != 0) {
        printMenu();
        option = askInt("Votre choix : ");

        switch (option) {
            case 0:
                printf("Au revoir !\n");
                break;
            case 1:
                if (nextGeneration(grid) != 0) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    option = 0;
                    break;
                }
                generation++;
                printGrid(grid, generation);
                break;
            case 3: {
                char name[128];
                askString("Nom de la sauvegarde : ", name, sizeof(name));
                if (name[0] == '\0') {
                    printf("Erreur : nom de sauvegarde invalide.\n");
                } else if (saveGrid(grid, name) != 0) {
                    printf("Erreur : impossible de sauvegarder la grille dans %s/%s.txt.\n",
                           SAVE_DIRECTORY, name);
                } else {
                    printf("Grille sauvegardée dans %s/%s.txt.\n", SAVE_DIRECTORY, name);
                }
                break;
            }
            case 4: {
                char path[512];
                askString("Chemin du fichier : ", path, sizeof(path));
                Cell **loaded = loadGrid(path);
                if (loaded == NULL) {
                    printf("Erreur : impossible de charger la grille depuis %s.\n", path);
                } else {
                    freeGrid(grid);
                    grid = loaded;
                    generation = 0;
                    printf("Grille chargée depuis %s.\n", path);
                    printGrid(grid, generation);
                }
                break;
            }
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}
