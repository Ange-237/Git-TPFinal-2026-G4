#ifndef GRID_H
#define GRID_H

#define GRID_SIZE 20

#define DEAD  0
#define ALIVE 1

typedef struct Cell {
    int status; /* DEAD ou ALIVE */
} Cell;

/* Alloue une grille GRID_SIZE x GRID_SIZE de cellules mortes. NULL si échec. */
Cell **createEmptyGrid(void);

/* Alloue une grille remplie aléatoirement (1 chance sur 2 d'être vivante). NULL si échec. */
Cell **createRandomGrid(void);

/* Alloue une copie de la grille source. NULL si échec. */
Cell **copyGrid(Cell **source);

/* Retourne le nombre de cellules vivantes dans la grille. */
int countAliveCells(Cell **grid);

/* Retourne 1 si les grilles sont identiques, 0 sinon. */
int gridsAreEqual(Cell **a, Cell **b);

/* Libère toute la mémoire d'une grille (accepte NULL). */
void freeGrid(Cell **grid);

#endif
