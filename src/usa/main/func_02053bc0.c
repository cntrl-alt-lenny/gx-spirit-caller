extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *DArray_GetItem(char *array, int index);
extern char data_020ffa20[];
extern char data_020ffa24[];

void *func_02053bc0(char *vec, int (*fn)(void *, void *), void *arg) {
    int i;
    void *e;

    if (fn == 0) {
        Assert_Fail(data_020ffa20, data_020ffa24, 0, 0x121);
    }
    for (i = *(int *)vec - 1; i >= 0; i--) {
        e = DArray_GetItem(vec, i);
        if (fn(e, arg) == 0) {
            return e;
        }
    }
    return 0;
}
