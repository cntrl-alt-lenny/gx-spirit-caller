/* DArray_SortItems: sort the items of an array object with Runtime_SortArray (qsort). */
#include "../game/runtime_state.h"

typedef int (*Compare)(const void *, const void *);

#include "../game/buddy_service.h"

void DArray_SortItems(DArray *self, Compare compare) {
    Runtime_SortArray(self->list, self->count, self->elemSize, compare);
}
