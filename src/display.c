/*
 * Game of Life — affichage et saisies
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include "display.h"

void printGrid(Cell **grid, int generation)
{
    printf("\n=== Génération %d ===\n", generation);
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j].status == ALIVE ? SYMBOL_ALIVE : SYMBOL_DEAD);
        }
        printf("\n");
    }
    printf("Population : %d cellules\n", countAliveCells(grid));
}

void printMenu(void)
{
    printf("\n");
    printf("1 - Génération suivante\n");
    printf("2 - Lancer plusieurs générations\n");
    printf("0 - Quitter\n");
}

int askInt(const char *question)
{
    char buffer[64];
    char *end;

    while (1) {
        printf("%s", question);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            /* Fin de l'entrée (Ctrl+D) : on considère que l'utilisateur quitte */
            return 0;
        }
        buffer[strcspn(buffer, "\n")] = '\0';

        errno = 0;
        long value = strtol(buffer, &end, 10);
        if (end != buffer && *end == '\0' && errno != ERANGE
            && value >= INT_MIN && value <= INT_MAX) {
            return (int) value;
        }
        printf("Saisie invalide, veuillez entrer un nombre.\n");
    }
}
