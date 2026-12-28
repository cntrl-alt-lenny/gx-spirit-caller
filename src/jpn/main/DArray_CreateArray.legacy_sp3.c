#include "../game/buddy_service.h"

extern char gDArrayAssertArray[];
extern char gDArrayFileName[];
extern char gDArrayAssertElemSize[];
extern char gDArrayAssertList[];

/* `capacity` is also the number of slots added each time the array is full; 0 means 8. */
void *DArray_CreateArray(int elemSize, int capacity, void (*disposeItem)(void *item)) {
    DArray *array = GsMem_Alloc(sizeof(DArray));

    if (array == 0) {
        Assert_Fail(gDArrayAssertArray, gDArrayFileName, 0, 0x52);
    }
    if (elemSize == 0) {
        Assert_Fail(gDArrayAssertElemSize, gDArrayFileName, 0, 0x53);
    }

    if (capacity == 0) {
        capacity = 8;
    }

    array->count = 0;
    array->capacity = capacity;
    array->elemSize = elemSize;
    array->growBy = capacity;
    array->disposeItem = disposeItem;

    if (array->capacity != 0) {
        array->list = GsMem_Alloc(array->capacity * array->elemSize);
        /* volatile: the original reads the member back from memory. */
        if (*(char *volatile *)&array->list == 0) {
            Assert_Fail(gDArrayAssertList, gDArrayFileName, 0, 0x5e);
        }
    } else {
        array->list = 0;
    }

    return array;
}
