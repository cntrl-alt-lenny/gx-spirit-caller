typedef struct {
    char **lists;
    int count;
} Set;

extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *func_02053c34(char *vec, int (*fn)(void *, void *), void *arg);
extern char data_020ffb7c[];
extern char data_020ffb80[];

void *GsHash_FindByCallback(Set *s, int (*fn)(void *, void *), void *arg) {
    int i;
    void *r;

    if (fn == 0) {
        Assert_Fail(data_020ffb7c, data_020ffb80, 0, 0xd3);
    }
    for (i = 0; i < s->count; i++) {
        r = func_02053c34(s->lists[i], fn, arg);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}
