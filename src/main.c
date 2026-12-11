/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"
#include "settings.h"

/* Demande un pourcentage de densité et redemande tant qu'il n'est pas entre 0 et 100. */
static int askDensity(void)
{
    int density;

    do {
        density = askInt("Densité de cellules vivantes (0-100) : ");
    } while (density < 0 || density > 100);

    return density;
}

/* Change les symboles des cellules vivantes et mortes. Retourne 0 si annulé (fin d'entrée). */
static int changeSymbols(void)
{
    Settings *settings = getSettings();
    char alive;
    char dead;

    for (;;) {
        alive = askChar("Symbole des cellules vivantes : ");
        if (alive == '\0') {
            return 0;
        }

        dead = askChar("Symbole des cellules mortes : ");
        if (dead == '\0') {
            return 0;
        }

        if (alive != dead) {
            break;
        }
        printf("Les deux symboles doivent être différents.\n");
    }

    settings->aliveSymbol = alive;
    settings->deadSymbol = dead;
    printf("Symboles mis à jour : '%c' (vivante), '%c' (morte).\n", alive, dead);
    return 1;
}

/* Génère une nouvelle grille avec la densité choisie. Retourne 0 si OK, -1 si erreur mémoire. */
static int generateRandomGrid(Cell ***grid, int *generation)
{
    Settings *settings = getSettings();

    settings->density = askDensity();

    Cell **newGrid = createRandomGridWithDensity(settings->density);
    if (newGrid == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return -1;
    }

    freeGrid(*grid);
    *grid = newGrid;
    *generation = 0;
    printf("Nouvelle grille générée avec une densité de %d %%.\n", settings->density);
    return 0;
}

/* Active ou désactive les bords toriques. */
static void toggleToroidal(void)
{
    Settings *settings = getSettings();

    settings->toroidal = !settings->toroidal;
    printf("Bords toriques : %s.\n", settings->toroidal ? "activés" : "désactivés");
}

/* Sous-menu des paramètres (option 5). */
static void settingsMenu(Cell ***grid, int *generation)
{
    int option = -1;

    while (option != 0) {
        printSettingsMenu();
        option = askInt("Votre choix : ");

        switch (option) {
            case 0:
                break;
            case 1:
                changeSymbols();
                printGrid(*grid, *generation);
                break;
            case 2:
                if (generateRandomGrid(grid, generation) == 0) {
                    printGrid(*grid, *generation);
                }
                break;
            case 3:
                toggleToroidal();
                printGrid(*grid, *generation);
                break;
            default:
                printf("Option inconnue.\n");
                break;
        }
    }
}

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
            case 5:
                settingsMenu(&grid, &generation);
                break;
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}
