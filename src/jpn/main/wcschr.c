#include "../game/runtime_string.h"

unsigned short *wcschr(unsigned short *str, unsigned short needle) {
    unsigned short c = *str++;

    if (c != 0) {
        do {
            if (c == needle) {
                return str - 1;
            }
            c = *str++;
        } while (c != 0);
    }
    if (needle != 0) {
        return 0;
    }
    return str - 1;
}
