#include "../game/buddy_service.h"

int Runtime_GetStringLength(const char *s) {
    int n = -1;
    do {
        n++;
    } while (*s++);
    return n;
}
