/*
 * Game of Life — affichage et saisies
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "display.h"
#include "settings.h"

void printGrid(Cell **grid, int generation)
{
    printf("\n=== Génération %d ===\n", generation);
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j].status == ALIVE ? getSettings()->aliveSymbol
                                                     : getSettings()->deadSymbol);        }
        printf("\n");
    }
}

void printMenu(void)
{
    printf("\n");
    printf("1 - Génération suivante\n");
    printf("5 - Paramètres\n");
    printf("0 - Quitter\n");
}

void printSettingsMenu(void)
{
    printf("\n");
    printf("1 - Changer les symboles\n");
    printf("2 - Nouvelle grille aléatoire (densité au choix)\n");
    printf("3 - Activer / désactiver les bords toriques\n");
    printf("0 - Retour\n");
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

        long value = strtol(buffer, &end, 10);
        if (end != buffer && *end == '\0') {
            return (int) value;
        }
        printf("Saisie invalide, veuillez entrer un nombre.\n");
    }
}
