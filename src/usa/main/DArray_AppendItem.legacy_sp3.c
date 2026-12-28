#include "../game/buddy_service.h"

extern char gDArrayFileName[];
extern char gDArrayAssertArray[];
extern void DArray_InsertItem(DArray *array, void *item, int index);

void DArray_AppendItem(DArray *array, void *item) {
    if (array == 0) {
        Assert_Fail(gDArrayAssertArray, gDArrayFileName, 0, 0xa0);
    }
    if (array == 0) return;
    DArray_InsertItem(array, item, array->count);
}
