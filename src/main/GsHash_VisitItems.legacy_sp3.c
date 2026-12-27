typedef struct {
    char **lists;
    int count;
} Set;

extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void func_02053ca8(char *vec, void (*fn)(void *, void *), void *arg);
extern char data_020ffb7c[];
extern char data_020ffb80[];

void GsHash_VisitItems(Set *s, void (*fn)(void *, void *), void *arg) {
    int i;

    if (fn == 0) {
        Assert_Fail(data_020ffb7c, data_020ffb80, 0, 0xb6);
    }
    for (i = 0; i < s->count; i++) {
        func_02053ca8(s->lists[i], fn, arg);
    }
}
