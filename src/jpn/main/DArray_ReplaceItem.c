#include "../game/array_checks.h"
#include "../game/buddy_service.h"

/* Disposes of the item at `index` and copies the new one over it. */
void DArray_ReplaceItem(DArray *array, void *item, int index) {
    if (index < 0 || index >= array->count) {
        Assert_Fail(gDArrayIndexAssertText, gDArrayFileName, 0, 0xd3);
    }

    DArray_DisposeItem(array, index);
    DArray_CopyIntoSlot(array, item, index);
}
