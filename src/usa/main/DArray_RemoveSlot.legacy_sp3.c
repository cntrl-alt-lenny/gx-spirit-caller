#include <runtime/string.h>
#include "../game/buddy_service.h"

extern char gDArrayFileName[];
extern char gDArrayIndexAssertText[];

/* Takes the slot out of the array, moving the later items down. The item is not disposed of. */
void DArray_RemoveSlot(DArray *array, int index) {
    int countMinus1;
    void *p1;
    void *p2;

    if (index < 0 || index >= array->count) {
        Assert_Fail(gDArrayIndexAssertText, gDArrayFileName, 0, 0xc0);
    }

    countMinus1 = array->count - 1;
    if (index < countMinus1) {
        p1 = DArray_GetItem(array, index);
        p2 = DArray_GetItem(array, index + 1);
        memmove(p1, p2, array->elemSize * (countMinus1 - index));
    }

    array->count = array->count - 1;
}
