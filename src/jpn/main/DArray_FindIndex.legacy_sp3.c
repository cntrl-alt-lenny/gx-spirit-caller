#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

/* The index of the item that matches `key`, from `start` on, or -1. With `isSorted` the search is
 * binary. */
int DArray_FindIndex(DArray *array, void *key, CompareFunction compare, int start, int isSorted) {
    int found = 1;
    int count;
    char *item;

    if (array == 0 || (count = array->count) == 0) {
        return -1;
    }
    if (isSorted != 0) {
        char *first = DArray_GetItem(array, start);
        item = DArray_FindInsertionPoint(key, first, count - start, array->elemSize, compare,
                                         &found);
    } else {
        char *first = DArray_GetItem(array, start);
        item = DArray_FindLinearMatch(key, first, count - start, array->elemSize, compare);
    }
    if (item != 0 && found != 0) {
        return (item - array->list) / array->elemSize;
    }
    return -1;
}
