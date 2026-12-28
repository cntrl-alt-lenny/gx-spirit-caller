#include "../game/buddy_service.h"

extern char gDArrayFileName[];
extern char gDArrayIndexAssertText[];
extern void DArray_RemoveSlot(DArray *array, int index);

void DArray_DeleteItem(DArray *array, int index) {
    if (index < 0 || index >= array->count)
        Assert_Fail(gDArrayIndexAssertText, gDArrayFileName, 0, 0xca);

    DArray_DisposeItem(array, index);
    DArray_RemoveSlot(array, index);
}
