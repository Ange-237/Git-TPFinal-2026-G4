#ifndef FILE_H
#define FILE_H

#include "grid.h"

#define SAVES_DIR "saves"

/*
 * Sauvegarde la grille dans saves/<name>.txt
 * (GRID_SIZE lignes de GRID_SIZE caractères : 'X' vivante, '.' morte).
 * Retourne 0 si OK, -1 en cas d'erreur (nom invalide, fichier non ouvrable, écriture échouée).
 */
int saveGrid(Cell **grid, const char *name);

/*
 * Charge une grille depuis le fichier `path`.
 * Retourne la nouvelle grille allouée, ou NULL si le fichier est introuvable ou invalide
 * (mauvaise taille, caractère inconnu). Dans ce cas, un message d'erreur est affiché.
 * L'appelant est responsable de libérer la grille retournée avec freeGrid().
 */
Cell **loadGrid(const char *path);

#endif