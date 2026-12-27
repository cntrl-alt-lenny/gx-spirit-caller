extern char data_020ffaac[];
extern char data_020ffaa0[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int DArray_FindIndex(int *p, void *a1, int (*a2)(void *, void *), int a3, int a5);
extern void DArray_AppendItem(void *self, void *val);
extern void func_02053d88(void *self, void *arg1, int idx);

typedef struct {
    void **items;                     /* +0x0 */
    void *ctx;                        /* +0x4 */
    char pad8[4];                     /* +0x8 */
    int (*cb)(void *param1, void *ctx); /* +0xc */
    int (*a2)(void *, void *);                           /* +0x10 */
} Self02054568;

void GsHash_SetItem(Self02054568 *self, void *param1) {
    int slot;
    int result;

    if (self == 0) Assert_Fail(data_020ffaac, data_020ffaa0, 0, 0x71);
    if (self == 0) return;

    slot = self->cb(param1, self->ctx);

    result = DArray_FindIndex((int *)self->items[slot], param1, self->a2, 0, 0);
    if (result == -1) {
        DArray_AppendItem(self->items[slot], param1);
    } else {
        func_02053d88(self->items[slot], param1, result);
    }
}
