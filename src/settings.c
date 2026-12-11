/*
 * Game of Life — réglages du jeu
 */

#include "settings.h"

static Settings settings = {
    DEFAULT_ALIVE_SYMBOL,
    DEFAULT_DEAD_SYMBOL,
    DEFAULT_DENSITY,
    DEFAULT_TOROIDAL
};

Settings *getSettings(void)
{
    return &settings;
}
