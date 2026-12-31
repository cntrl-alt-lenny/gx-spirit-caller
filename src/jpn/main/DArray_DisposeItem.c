#include "../game/buddy_service.h"

/* Calls the array's disposeItem, if it has one, with the item. */
void DArray_DisposeItem(DArray *array, int index) {
    if (array->disposeItem != 0) {
        array->disposeItem(DArray_GetItem(array, index));
    }
}
