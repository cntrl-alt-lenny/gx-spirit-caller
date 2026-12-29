#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

/* Deletes every item, the last one first. */
void DArray_ClearItems(DArray *array) {
    int i = DArray_GetCount(array) - 1;
    while (i >= 0) {
        DArray_DeleteItem(array, i);
        i--;
    }
}
