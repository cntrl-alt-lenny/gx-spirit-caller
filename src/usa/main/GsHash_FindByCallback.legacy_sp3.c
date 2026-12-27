typedef struct {
    char **lists;
    int count;
} Set;

extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *func_02053bc0(char *vec, int (*fn)(void *, void *), void *arg);
extern char data_020ffa9c[];
extern char data_020ffaa0[];

void *GsHash_FindByCallback(Set *s, int (*fn)(void *, void *), void *arg) {
    int i;
    void *r;

    if (fn == 0) {
        Assert_Fail(data_020ffa9c, data_020ffaa0, 0, 0xd3);
    }
    for (i = 0; i < s->count; i++) {
        r = func_02053bc0(s->lists[i], fn, arg);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}
