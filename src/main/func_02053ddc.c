/* func_02053ddc: sort the items of an array object with func_020a97b8 (qsort). */
typedef int (*Compare)(const void *, const void *);

typedef struct {
    unsigned int count; /* 0x00 */
    char pad4[0x4];
    unsigned int size;  /* 0x08 */
    char padc[0x8];
    void *items;        /* 0x14 */
} Array;

extern void func_020a97b8(void *base, unsigned int count, unsigned int size, Compare compare);

void func_02053ddc(Array *self, Compare compare) {
    func_020a97b8(self->items, self->count, self->size, compare);
}
