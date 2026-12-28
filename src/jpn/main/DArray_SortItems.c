/* DArray_SortItems: sort the items of an array object with Runtime_SortArray (qsort). */
typedef int (*Compare)(const void *, const void *);

#include "../game/buddy_service.h"

extern void Runtime_SortArray(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));

void DArray_SortItems(DArray *self, Compare compare) {
    Runtime_SortArray(self->list, self->count, self->elemSize, compare);
}
