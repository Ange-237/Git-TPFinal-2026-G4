#ifndef SETTINGS_H
#define SETTINGS_H

typedef struct {
    char aliveSymbol;   /* symbole d'une cellule vivante */
    char deadSymbol;    /* symbole d'une cellule morte */
    int  density;       /* pourcentage de cellules vivantes (0 à 100) */
    int  toroidal;      /* bords toriques : 1 = activé, 0 = désactivé */
} Settings;

Settings *getSettings(void);

#endif