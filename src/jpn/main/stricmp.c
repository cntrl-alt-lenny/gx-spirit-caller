#include "../game/runtime_string.h"
#include "../game/character_tables.h"

int stricmp(const unsigned char *s1, const unsigned char *s2) {
    unsigned char c1, c2;

    do {
        int a = *s1++;
        int b;

        c1 = (a < 0 || a >= 0x80) ? a : gCharToLowerTable[a];
        b = *s2++;
        c2 = (b < 0 || b >= 0x80) ? b : gCharToLowerTable[b];
        if (c1 < c2) {
            return -1;
        }
        if (c1 > c2) {
            return 1;
        }
    } while (c1 != 0);
    return 0;
}
