extern int func_020469f0(int *out);
extern int func_02046a58(void);
extern int func_020527a4(int a, int b, int c);
extern int func_02052644(int idx, int arg1);

typedef struct {
    char pad[0xe9c];
    int stride;
    int base;
    int unused;
    int value;
} Context;

void func_02032790(Context *ctx) {
    int list;
    int i;
    int skipped;
    int count;
    count = func_020469f0(&list);
    skipped = 0;
    for (i = 0; i < count; i++) {
        int item = ((unsigned char *)list)[i];
        if (item == func_02046a58()) {
            skipped++;
        } else {
            int stride = ctx->stride;
            int base = ctx->base;
            int offset = i - skipped;
            base += offset * stride;
            func_020527a4(item, base, stride);
            func_02052644(((unsigned char *)list)[i], ctx->value);
        }
    }
}


