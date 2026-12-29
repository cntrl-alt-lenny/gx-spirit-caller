#pragma thumb on
#include "ov004_aoss.h"

/* Return 0 for bytes 32 to 127 inclusive, otherwise -1. */
int Ov004_CheckAossText(const char *s, int length) {
    int i;

    for (i = 0; i < length; i++) {
        u8 c = *s++;

        if (c < 32 || c > 127) {
            return -1;
        }
    }
    return 0;
}
