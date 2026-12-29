#include "../game/buddy_profiles.h"
#include <runtime/string.h>
#include "../game/buddy_service.h"

extern char gDArrayFileName[];
extern char gDArrayIndexAssertText[];

/* Takes the slot out of the array, moving the later items down. The item is not disposed of. */
void DArray_RemoveSlot(DArray *array, int index) {
    int lastIndex;
    void *dst;
    void *src;

    if (index < 0 || index >= array->count) {
        Assert_Fail(gDArrayIndexAssertText, gDArrayFileName, 0, 0xc0);
    }

    lastIndex = array->count - 1;
    if (index < lastIndex) {
        dst = DArray_GetItem(array, index);
        src = DArray_GetItem(array, index + 1);
        memmove(dst, src, array->elemSize * (lastIndex - index));
    }

    array->count = array->count - 1;
}
