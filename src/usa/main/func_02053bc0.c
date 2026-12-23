extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern void *func_0205405c(char *s, int index);
extern char data_020ffa20[];
extern char data_020ffa24[];

void *func_02053bc0(char *vec, int (*fn)(void *, void *), void *arg) {
    int i;
    void *e;

    if (fn == 0) {
        func_020a6c60(data_020ffa20, data_020ffa24, 0, 0x121);
    }
    for (i = *(int *)vec - 1; i >= 0; i--) {
        e = func_0205405c(vec, i);
        if (fn(e, arg) == 0) {
            return e;
        }
    }
    return 0;
}
