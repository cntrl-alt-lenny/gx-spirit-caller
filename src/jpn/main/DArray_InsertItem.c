#include <runtime/string.h>
#include "../game/buddy_service.h"

extern char gDArrayFileName[];
extern char gDArrayInsertIndexAssertText[];
extern void DArray_GrowArray(DArray *array);

/* The bytes need the count read again at each use. */
#define COUNT (*(volatile int *)&array->count)

/* Puts a copy of the item at `index`, moving the later ones up. */
void DArray_InsertItem(DArray *array, void *item, int index) {
    int last;
    void *dst;

    if (!(index >= 0 && index <= COUNT)) {
        Assert_Fail(gDArrayInsertIndexAssertText, gDArrayFileName, 0, 0xa7);
    }

    if (COUNT == array->capacity) {
        DArray_GrowArray(array);
    }

    COUNT++;
    last = COUNT - 1;
    if (index < last) {
        dst = DArray_GetItem(array, index + 1);
        memmove(dst, DArray_GetItem(array, index), array->elemSize * (last - index));
    }
    DArray_CopyIntoSlot(array, item, index);
}
