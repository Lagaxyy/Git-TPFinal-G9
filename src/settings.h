#ifndef SETTINGS_H
#define SETTINGS_H

#define DEFAULT_ALIVE_SYMBOL 'X'
#define DEFAULT_DEAD_SYMBOL  '.'
#define DEFAULT_DENSITY      50
#define DEFAULT_TOROIDAL     0

/* Réglages courants du jeu. */
typedef struct Settings {
    char aliveSymbol; /* caractère affiché pour une cellule vivante */
    char deadSymbol;  /* caractère affiché pour une cellule morte */
    int density;      /* pourcentage de cellules vivantes d'une grille aléatoire (0 à 100) */
    int toroidal;     /* 1 si les bords se referment sur eux-mêmes, 0 sinon */
} Settings;

/* Retourne les réglages courants (statiques, modifiables directement). */
Settings *getSettings(void);

#endif
