/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"
#include "settings.h"

/* Lit un seul caractère (redemande tant que la saisie est invalide). */
static char askChar(const char *question)
{
    char buffer[64];

    while (1) {
        printf("%s", question);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return '?';
        }
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strlen(buffer) == 1 && buffer[0] != ' ') {
            return buffer[0];
        }
        printf("Saisie invalide, entrez un seul caractère.\n");
    }
}

/* Crée une grille dont chaque cellule a `density` % de chances d'être vivante. */
static Cell **createGridWithDensity(int density)
{
    Cell **grid = createEmptyGrid();      /* au lieu de createRandomGrid() */
    if (grid == NULL) {
        return NULL;
    }
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].status = (rand() % 100 < density) ? ALIVE : DEAD;
        }
    }
    return grid;
}

/* Sous-menu Paramètres. Retourne la grille (éventuellement remplacée). */
static Cell **settingsMenu(Cell **grid, int *generation)
{
    Settings *settings = getSettings();
    int choice = -1;

    while (choice != 0) {
        printSettingsMenu();
        choice = askInt("Votre choix : ");

        switch (choice) {
            case 0:
                break;
            case 1:
                settings->aliveSymbol = askChar("Symbole des cellules vivantes : ");
                settings->deadSymbol  = askChar("Symbole des cellules mortes : ");
                printGrid(grid, *generation);
                break;
            case 2: {
                int density = askInt("Densité (0 à 100) : ");
                while (density < 0 || density > 100) {
                    density = askInt("Densité invalide, entrez un nombre entre 0 et 100 : ");
                }
                Cell **newGrid = createGridWithDensity(density);
                if (newGrid == NULL) {
                    fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
                    break;              /* on garde l'ancienne grille */
                }
                freeGrid(grid);         /* l'ancienne grille est libérée */
                grid = newGrid;
                settings->density = density;
                *generation = 0;
                printGrid(grid, *generation);
                break;
            }
            case 3:
                settings->toroidal = !settings->toroidal;
                printf("Bords toriques %s.\n", settings->toroidal ? "activés" : "désactivés");
                break;
            default:
                printf("Option inconnue.\n");
                break;
        }
    }
    return grid;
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
                grid = settingsMenu(grid, &generation);
                break;
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}