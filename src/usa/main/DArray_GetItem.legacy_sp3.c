#include "../game/array_checks.h"
#include "../game/buddy_service.h"

/* An index outside the array fails an assertion. */
void *DArray_GetItem(DArray *array, int index) {
    if (index < 0 || index >= array->count) {
        Assert_Fail(gDArrayIndexAssertText, gDArrayFileName, 0, 0x94);
    }
    if (index < 0 || index >= array->count) {
        return 0;
    }
    return array->list + array->elemSize * index;
}
