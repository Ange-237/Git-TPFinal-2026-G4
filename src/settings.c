#include "settings.h"

/* Réglages courants, avec les valeurs par défaut */
static Settings currentSettings = {
    'X',   /* vivant */
    '.',   /* mort */
    50,    /* densité 50 % */
    0      /* bords toriques désactivés */
};

Settings *getSettings(void)
{
    return &currentSettings;
}