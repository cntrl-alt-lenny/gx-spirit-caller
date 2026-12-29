#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

extern char gDArrayAssertList[];
extern char gDArrayFileName[];

void DArray_GrowArray(DArray *array) {
    array->capacity = array->capacity + array->growBy;
    array->list = GsMem_ResizeBlock(array->list, array->capacity * array->elemSize);
    if (array->list == 0) {
        Assert_Fail(gDArrayAssertList, gDArrayFileName, 0, 0x41);
    }
}
