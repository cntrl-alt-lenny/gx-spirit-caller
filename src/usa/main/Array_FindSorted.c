#include "../game/scene2d.h"

/* Return the first matching index, or count on a miss. In the latter case
 * searchPlace still records the last index tested. */
int Array_FindSorted(const void *key, const void *array, unsigned short count, int size,
    int (*compare)(const void *, const void *)) {
    const char *base = array;
    const char *entry;
    int middle;
    int low;
    int high;
    int order;

    low = 0;
    high = count - 1;
    do {
        middle = (high + low) / 2;
        entry = base + size * middle;
        order = compare(key, entry);
        if (order == 0) {
            middle--;
            while (entry > base && compare(key, base + middle * size) == 0) {
                entry = base + size * (unsigned int)middle;
                middle--;
            }
            gSharedState.searchPlace = middle + 1;
            return middle + 1;
        }
        if (order < 0) {
            high = middle - 1;
        } else {
            low = middle + 1;
        }
    } while (high >= low);
    gSharedState.searchPlace = middle;
    return count;
}
