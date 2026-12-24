extern char data_020ffaac[];
extern char data_020ffaa0[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void func_020540d4(void *p);
extern void GsMem_Free(void *p);

typedef struct {
    void **items;   /* +0x0 */
    int count;      /* +0x4 */
} Self02054684;

void func_02054610(Self02054684 *self) {
    int i;

    if (self == 0) Assert_Fail(data_020ffaac, data_020ffaa0, 0, 0x51);
    if (self == 0) return;

    for (i = 0; i < self->count; i++) {
        func_020540d4(self->items[i]);
    }
    GsMem_Free(self->items);
    GsMem_Free(self);
}
