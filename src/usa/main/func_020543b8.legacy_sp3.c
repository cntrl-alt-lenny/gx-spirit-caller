extern char data_020ffaac[];
extern char data_020ffaa0[];
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern int func_02053c9c(int *p, int a1, int a2, int a3, int a5);
extern void *func_0205405c(char *s, int index);
typedef struct {
    int **items;
    int ctx;
    int pad8;
    int (*cb)(int, int);
    int a2;
} Set;
void *func_020543b8(Set *self, int key) {
    int slot;
    int result;
    if (self == 0) func_020a6c60(data_020ffaac, data_020ffaa0, 0, 0x94);
    if (self == 0) return 0;
    slot = self->cb(key, self->ctx);
    result = func_02053c9c(self->items[slot], key, self->a2, 0, 0);
    if (result == -1) return 0;
    return func_0205405c((char *)self->items[slot], result);
}
