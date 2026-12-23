typedef struct {
    int state[4];
    unsigned long long count;
    unsigned char buf[64];
} Ctx;

extern unsigned char data_021023e4[];
extern void func_020990b0(Ctx *ctx, const unsigned char *data, unsigned int len);
extern void func_02098c04(Ctx *ctx);
extern void func_02094500(void *dst, int val, unsigned int size);
extern void func_02094688(const void *src, void *dst, unsigned int size);

void func_02098fec(unsigned char *out, Ctx *ctx) {
    unsigned long long bits = ctx->count << 3;
    unsigned int off;
    unsigned int space;
    func_020990b0(ctx, data_021023e4, 1);
    off = (unsigned int)(ctx->count & 0x3f);
    space = 0x40 - off;
    if (space < 8) {
        func_02094500(ctx->buf + off, 0, space);
        func_02098c04(ctx);
        off = 0;
        space = 0x40;
    }
    if (space > 8) {
        func_02094500(ctx->buf + off, 0, space - 8);
    }
    *(unsigned long long *)(ctx->buf + 0x38) = bits;
    func_02098c04(ctx);
    func_02094688(ctx, out, 0x10);
    func_02094500(ctx, 0, 0x58);
}
