#include "../game/array_checks.h"
#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

void DArray_DeleteItem(DArray *array, int index) {
    if (index < 0 || index >= array->count) {
        Assert_Fail(gDArrayIndexAssertText, gDArrayFileName, 0, 0xca);
    }

    DArray_DisposeItem(array, index);
    DArray_RemoveSlot(array, index);
}
