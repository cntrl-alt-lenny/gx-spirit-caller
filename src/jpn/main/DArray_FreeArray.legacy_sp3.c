#include "../game/array_checks.h"
#include "../game/buddy_service.h"

void DArray_FreeArray(DArray *array) {
    int i;

    if (!array) {
        Assert_Fail(gDArrayAssertArray, gDArrayFileName, 0, 0x69);
    }
    for (i = 0; i < array->count; i++) {
        DArray_DisposeItem(array, i);
    }
    GsMem_Free(array->list);
    GsMem_Free(array);
}
