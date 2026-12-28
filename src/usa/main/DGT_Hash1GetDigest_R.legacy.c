#include <nitro/mi.h>

typedef struct {
    int state[4];
    unsigned long long count;
    unsigned char buf[64];
} Ctx;

extern unsigned char gDgtHash1PaddingByte[];
extern void DGT_Hash1SetSource(Ctx *ctx, const unsigned char *data, unsigned int len);
extern void ProcessBlock(Ctx *ctx);
extern void func_02094688(const void *src, void *dst, unsigned int size);

void DGT_Hash1GetDigest_R(unsigned char *out, Ctx *ctx) {
    unsigned long long bits = ctx->count << 3;
    unsigned int off;
    unsigned int space;
    DGT_Hash1SetSource(ctx, gDgtHash1PaddingByte, 1);
    off = (unsigned int)(ctx->count & 0x3f);
    space = 0x40 - off;
    if (space < 8) {
        MI_CpuFill8(ctx->buf + off, 0, space);
        ProcessBlock(ctx);
        off = 0;
        space = 0x40;
    }
    if (space > 8) {
        MI_CpuFill8(ctx->buf + off, 0, space - 8);
    }
    *(unsigned long long *)(ctx->buf + 0x38) = bits;
    ProcessBlock(ctx);
    func_02094688(ctx, out, 0x10);
    MI_CpuFill8(ctx, 0, 0x58);
}
