#include <stdio.h>
#include <string.h>
#include "file.h"

int askLine(const char *question, char *buffer, size_t size)
{
    if (buffer == NULL || size < 2) {
        return -1;
    }
    printf("%s", question);
    fflush(stdout);
    while (fgets(buffer, (int) size, stdin) != NULL) {
        size_t len = strcspn(buffer, "\r\n");
        if (buffer[len] == '\0' && len == size - 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            printf("Saisie trop longue.\n%s", question);
            fflush(stdout);
            continue;
        }
        buffer[len] = '\0';
        if (len > 0) {
            return 0;
        }
    }
    return -1;
}

int saveGrid(Cell **grid, const char *name)
{
    char path[128];

    if (grid == NULL || name == NULL || name[0] == '\0'
        || strchr(name, '/') != NULL || strchr(name, '\\') != NULL) {
        fprintf(stderr, "Erreur : nom de sauvegarde invalide.\n");
        return -1;
    }

    int n = snprintf(path, sizeof path, "%s/%s.txt", SAVES_DIR, name);
    if (n < 0 || (size_t) n >= sizeof path) {
        fprintf(stderr, "Erreur : nom de sauvegarde trop long.\n");
        return -1;
    }

    FILE *f = fopen(path, "w");
    if (f == NULL) {
        fprintf(stderr, "Erreur : impossible de créer %s.\n", path);
        return -1;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            fputc(grid[i][j].status == ALIVE ? 'X' : '.', f);
        }
        fputc('\n', f);
    }

    if (fclose(f) != 0) {
        fprintf(stderr, "Erreur : écriture de %s échouée.\n", path);
        return -1;
    }

    printf("Grille sauvegardée dans %s.\n", path);
    return 0;
}
