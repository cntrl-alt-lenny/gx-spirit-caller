typedef struct { int a, b; } Pair;

extern void func_02098294(void *ctx);
extern int func_02098134(void *ctx, const char *name, Pair *out, void *buf);

int func_02098068(Pair *out, const char *name) {
    char ctx[0x4c];
    func_02098294(ctx);
    if (func_02098134(ctx, name, out, 0) != 0) {
        return 1;
    }
    return 0;
}
