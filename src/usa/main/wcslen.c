#include "../game/runtime_string.h"

int wcslen(const unsigned short *s) {
    int n = -1;
    do {
        n++;
    } while (*s++);
    return n;
}
