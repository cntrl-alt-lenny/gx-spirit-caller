#include "../game/ov002_duel.h"

/* A full buffer returns zero without advancing the script pointer. */
int Ov002_ReadPuzzleLine(char *line, int capacity, char **script) {
    char *cursor = *script;
    int length = 0;

    if (*cursor != 0) {
        int limit = capacity - 1;
        do {
            char c = *cursor++;
            line[length++] = c;
            if (length >= limit) {
                return 0;
            }
        } while (cursor[-1] != '\n' && *cursor != 0);
    }
    line[length] = 0;
    *script = cursor;
    return length;
}
