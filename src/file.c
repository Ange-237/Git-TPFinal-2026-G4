#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file.h"

#define FILE_ALIVE 'X'
#define FILE_DEAD  '.'

static int isValidName(const char *name)
{
    if (name == NULL || name[0] == '\0') return 0;
    for (const char *c = name; *c != '\0'; c++)
        if (*c == '/' || *c == '\\' || *c == ' ') return 0;
    return strcmp(name, ".") != 0 && strcmp(name, "..") != 0;
}

int saveGrid(Cell **grid, const char *name)
{
    if (!isValidName(name)) { fprintf(stderr, "Erreur : nom de sauvegarde invalide.\n"); return -1; }

    char path[256];
    int written = snprintf(path, sizeof(path), "%s/%s.txt", SAVES_DIR, name);
    if (written < 0 || (size_t) written >= sizeof(path)) { /* nom trop long */ return -1; }

    FILE *file = fopen(path, "w");
    if (file == NULL) { fprintf(stderr, "Erreur : impossible d'ouvrir '%s' en écriture.\n", path); return -1; }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++)
            fputc(grid[i][j].status == ALIVE ? FILE_ALIVE : FILE_DEAD, file);
        fputc('\n', file);
    }
    if (fclose(file) != 0) { fprintf(stderr, "Erreur : écriture de '%s' incomplète.\n", path); return -1; }

    printf("Grille sauvegardée dans '%s'.\n", path);
    return 0;
}

Cell **loadGrid(const char *path)
{
    FILE *file = fopen(path, "r");
    if (file == NULL) { fprintf(stderr, "Erreur : impossible d'ouvrir '%s'.\n", path); return NULL; }

    Cell **grid = createEmptyGrid();
    if (grid == NULL) { fprintf(stderr, "Erreur : mémoire insuffisante.\n"); fclose(file); return NULL; }

    char line[GRID_SIZE + 3];
    for (int i = 0; i < GRID_SIZE; i++) {
        if (fgets(line, sizeof(line), file) == NULL) { /* trop peu de lignes */ goto invalid; }
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) != (size_t) GRID_SIZE)        { /* mauvaise taille */ goto invalid; }
        for (int j = 0; j < GRID_SIZE; j++) {
            if (line[j] == FILE_ALIVE)      grid[i][j].status = ALIVE;
            else if (line[j] == FILE_DEAD)  grid[i][j].status = DEAD;
            else                            { /* caractère inconnu */ goto invalid; }
        }
    }
    while (fgets(line, sizeof(line), file) != NULL)    /* pas de lignes en trop */
        if (line[strspn(line, "\r\n")] != '\0') goto invalid;

    fclose(file);
    printf("Grille chargée depuis '%s'.\n", path);
    return grid;

invalid:
    freeGrid(grid);
    fclose(file);
    return NULL;
}