/* DArray_SortItems: sort the items of an array object with Runtime_SortArray (qsort). */
typedef int (*Compare)(const void *, const void *);

typedef struct {
    unsigned int count; /* 0x00 */
    char pad4[0x4];
    unsigned int size;  /* 0x08 */
    char padc[0x8];
    void *items;        /* 0x14 */
} Array;

extern void Runtime_SortArray(void *base, unsigned int count, unsigned int size, Compare compare);

void DArray_SortItems(Array *self, Compare compare) {
    Runtime_SortArray(self->items, self->count, self->size, compare);
}
