extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *DArray_GetItem(char *array, int index);
extern char data_020ffa20[];
extern char data_020ffa24[];

void func_02053c34(char *vec, void (*fn)(void *, void *), void *arg) {
    int i;

    if (fn == 0) {
        Assert_Fail(data_020ffa20, data_020ffa24, 0, 0x104);
    }
    for (i = *(int *)vec - 1; i >= 0; i--) {
        fn(DArray_GetItem(vec, i), arg);
    }
}
