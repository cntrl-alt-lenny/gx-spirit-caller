#include "../game/buddy_profiles.h"
#include "../game/datagrams.h"

extern char gDArrayFileName[];
extern char gDArrayComparatorAssertText[];

void DArray_InsertSorted(DArray *array, void *item, CompareFunction compare) {
    int found[2];
    char *entry;
    int index;

    if (compare == 0) {
        Assert_Fail(gDArrayComparatorAssertText, gDArrayFileName, 0, 0xb7);
    }

    entry = DArray_FindInsertionPoint(item, array->list, array->count, array->elemSize, compare,
                                      found);
    index = (entry - array->list) / array->elemSize;
    DArray_InsertItem(array, item, index);
}
