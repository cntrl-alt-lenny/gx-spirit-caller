extern char data_020ffaac[];
extern char data_020ffaa0[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int DArray_FindIndex(int *p, void *a1, int (*a2)(void *, void *), int a3, int a5);
extern void *DArray_GetItem(char *array, int index);
typedef struct {
    int **items;
    int ctx;
    int pad8;
    int (*cb)(void *, int);
    int (*a2)(void *, void *);
} Set;
void *GsHash_FindItem(Set *self, void *key) {
    int slot;
    int result;
    if (self == 0) Assert_Fail(data_020ffaac, data_020ffaa0, 0, 0x94);
    if (self == 0) return 0;
    slot = self->cb(key, self->ctx);
    result = DArray_FindIndex(self->items[slot], key, self->a2, 0, 0);
    if (result == -1) return 0;
    return DArray_GetItem((char *)self->items[slot], result);
}
