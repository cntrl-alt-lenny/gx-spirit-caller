#include "../game/buddy_profiles.h"

void *DArray_FindLinearMatch(void *key, char *base, int n, int size, int (*cmp)(void *, void *)) {
    int i;

    for (i = 0; i < n; i++) {
        if (cmp(key, base + i * size) == 0) {
            return base + size * i;
        }
    }
    return 0;
}
