extern char data_020ffb8c[];
extern char data_020ffb80[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int func_02053d10(int *p, int a1, int a2, int a3, int a5);
extern void *DArray_GetItem(char *s, int index);
typedef struct {
    int **items;
    int ctx;
    int pad8;
    int (*cb)(int, int);
    int a2;
} Set;
void *func_0205442c(Set *self, int key) {
    int slot;
    int result;
    if (self == 0) Assert_Fail(data_020ffb8c, data_020ffb80, 0, 0x94);
    if (self == 0) return 0;
    slot = self->cb(key, self->ctx);
    result = func_02053d10(self->items[slot], key, self->a2, 0, 0);
    if (result == -1) return 0;
    return DArray_GetItem((char *)self->items[slot], result);
}
