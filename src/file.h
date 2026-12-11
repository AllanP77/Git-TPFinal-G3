#ifndef FILE_H
#define FILE_H

#include <stddef.h>
#include "grid.h"

#define SAVES_DIR "saves"
#define NAME_MAX_LEN 64

/* Pose une question et lit une ligne non vide au clavier. 0 si OK, -1 sinon. */
int askLine(const char *question, char *buffer, size_t size);

/* Sauvegarde la grille dans saves/<name>.txt. 0 si OK, -1 si erreur. */
int saveGrid(Cell **grid, const char *name);

#endif