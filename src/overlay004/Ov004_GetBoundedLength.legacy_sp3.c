#include "ov004_wifi.h"

/* The length of a text that has a 0 at its end only if it is shorter than `max`. */
int Ov004_GetBoundedLength(const u8 *text, int max) {
    int i;

    for (i = 0; i < max; i++) {
        if (text[i] == 0) {
            break;
        }
    }
    return i;
}
