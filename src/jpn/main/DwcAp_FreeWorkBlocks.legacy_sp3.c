typedef struct {
    int pad;
    void (*fn)(int, void *, int);
    unsigned char flags;
} Context;
extern void *DwcAp_GetWorkBlock(int sel);

void DwcAp_FreeWorkBlocks(void) {
    Context *ctx = DwcAp_GetWorkBlock(1);
    if (ctx->flags & 0x10) {
        void *p = DwcAp_GetWorkBlock(0x10);
        ctx->flags &= ~0x10;
        ctx->fn(0x10, p, 0xd18);
    }
    if (ctx->flags & 8) {
        void *p = DwcAp_GetWorkBlock(8);
        ctx->flags &= ~8;
        ctx->fn(8, p, 0xc);
    }
    if (ctx->flags & 4) {
        void *p = DwcAp_GetWorkBlock(4);
        ctx->flags &= ~4;
        ctx->fn(4, p, 0x58);
    }
    if (ctx->flags & 2) {
        void *p = DwcAp_GetWorkBlock(2);
        ctx->flags &= ~2;
        ctx->fn(2, p, 0x2300);
    }
    if (ctx->flags & 1) {
        ctx->flags &= ~1;
        ctx->fn(1, ctx, 0x18);
    }
}
