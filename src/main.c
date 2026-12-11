/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"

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
            case 2: {
                int generationsToRun;
                do {
                    generationsToRun = askInt("Nombre de générations (1-1000) : ");
                    if (generationsToRun < 1 || generationsToRun > 1000) {
                        printf("Saisie invalide, entrez un nombre entre 1 et 1000.\n");
                    }
                } while (!feof(stdin)
                         && (generationsToRun < 1 || generationsToRun > 1000));

                if (feof(stdin)) {
                    option = 0;
                    break;
                }

                for (int i = 0; i < generationsToRun; i++) {
                    Cell **previous = copyGrid(grid);
                    if (previous == NULL) {
                        fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                        break;
                    }
                    if (nextGeneration(grid) != 0) {
                        fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                        freeGrid(previous);
                        break;
                    }

                    generation++;
                    printGrid(grid, generation);

                    int population = countAliveCells(grid);
                    int stable = gridsAreEqual(previous, grid);
                    freeGrid(previous);

                    if (population == 0) {
                        printf("Population éteinte à la génération %d.\n", generation);
                        break;
                    }
                    if (stable) {
                        printf("Population stable depuis la génération %d.\n", generation);
                        break;
                    }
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
