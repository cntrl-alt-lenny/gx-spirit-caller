#include <runtime/string.h>
#include "../game/buddy_service.h"

void DArray_CopyIntoSlot(DArray *array, void *item, int index) {
    void *slot = DArray_GetItem(array, index);

    memcpy(slot, item, array->elemSize);
}
