extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern void *func_0205405c(char *s, int index);
extern char data_020ffa20[];
extern char data_020ffa24[];

void func_02053c34(char *vec, void (*fn)(void *, void *), void *arg) {
    int i;

    if (fn == 0) {
        func_020a6c60(data_020ffa20, data_020ffa24, 0, 0x104);
    }
    for (i = *(int *)vec - 1; i >= 0; i--) {
        fn(func_0205405c(vec, i), arg);
    }
}
