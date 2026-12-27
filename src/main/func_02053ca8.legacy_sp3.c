extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *DArray_GetItem(char *array, int index);
extern char data_020ffb00[];
extern char data_020ffb04[];

void func_02053ca8(char *vec, void (*fn)(void *, void *), void *arg) {
    int i;

    if (fn == 0) {
        Assert_Fail(data_020ffb00, data_020ffb04, 0, 0x104);
    }
    for (i = *(int *)vec - 1; i >= 0; i--) {
        fn(DArray_GetItem(vec, i), arg);
    }
}
