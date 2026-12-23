typedef struct { int a, b; } Pair;

extern void func_02098388(void *ctx);
extern int func_02098228(void *ctx, const char *name, Pair *out, void *buf);

int func_0209815c(Pair *out, const char *name) {
    char ctx[0x4c];
    func_02098388(ctx);
    if (func_02098228(ctx, name, out, 0) != 0) {
        return 1;
    }
    return 0;
}
