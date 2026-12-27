typedef struct {
    int count;                 /* +0x00 */
    char _pad_8[0x8 - 0x4];
    int elemsize;                /* +0x08 */
    char _pad_14[0x14 - 0xc];
    char *f14;                       /* +0x14 */
} Self02053f48;

extern char data_020ffb04;
extern char data_020ffb30;
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *DArray_FindInsertionPoint(void *key, char *base, int count, int size,
                           int (*cmp)(void *, void *), int *found);
extern void DArray_InsertItem(Self02053f48 *arr, void *val, int idx);

void func_02053f48(Self02053f48 *self, void *val, int (*n)(void *, void *)) {
    int out_buf[2];
    char *entry;
    int idx;

    if (n == 0) {
        Assert_Fail(&data_020ffb30, &data_020ffb04, 0, 0xb7);
    }

    entry = DArray_FindInsertionPoint(val, self->f14, self->count, self->elemsize, n, out_buf);
    idx = (entry - self->f14) / self->elemsize;
    DArray_InsertItem(self, val, idx);
}
