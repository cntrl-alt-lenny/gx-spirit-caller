#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

extern char gDArrayFileName[];
extern char gDArrayIndexAssertText[];

void DArray_DeleteItem(DArray *array, int index) {
    if (index < 0 || index >= array->count)
        Assert_Fail(gDArrayIndexAssertText, gDArrayFileName, 0, 0xca);

    DArray_DisposeItem(array, index);
    DArray_RemoveSlot(array, index);
}
