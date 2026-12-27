extern char data_020ffb8c[];
extern char data_020ffb80[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void DArray_FreeArray(void *p);
extern void GsMem_Free(void *block);

typedef struct {
    void **items;   /* +0x0 */
    int count;      /* +0x4 */
} Self02054684;

void GsHash_FreeTable(Self02054684 *self) {
    int i;

    if (self == 0) Assert_Fail(data_020ffb8c, data_020ffb80, 0, 0x51);
    if (self == 0) return;

    for (i = 0; i < self->count; i++) {
        DArray_FreeArray(self->items[i]);
    }
    GsMem_Free(self->items);
    GsMem_Free(self);
}
