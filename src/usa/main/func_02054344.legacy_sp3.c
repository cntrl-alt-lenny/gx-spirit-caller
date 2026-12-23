typedef struct {
    char **lists;
    int count;
} Set;

extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern void func_02053c34(char *vec, void (*fn)(void *, void *), void *arg);
extern char data_020ffa9c[];
extern char data_020ffaa0[];

void func_02054344(Set *s, void (*fn)(void *, void *), void *arg) {
    int i;

    if (fn == 0) {
        func_020a6c60(data_020ffa9c, data_020ffaa0, 0, 0xb6);
    }
    for (i = 0; i < s->count; i++) {
        func_02053c34(s->lists[i], fn, arg);
    }
}
