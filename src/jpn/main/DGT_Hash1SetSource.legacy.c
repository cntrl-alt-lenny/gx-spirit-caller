#include "../game/digest_state.h"

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void ProcessBlock(Md5Context *ctx);

void DGT_Hash1SetSource(Md5Context *ctx, const unsigned char *data, unsigned int len) {
    unsigned int off;
    unsigned int space;
    unsigned int blocks;
    const unsigned char *p;
    off = (unsigned int)ctx->count & 0x3f;
    space = 0x40 - off;
    ctx->count += len;
    if (space > len) {
        if (len == 0) {
            return;
        }
        MI_CpuCopyBytes(data, ctx->buf + off, len);
        return;
    }
    MI_CpuCopyBytes(data, ctx->buf + off, space);
    ProcessBlock(ctx);
    len -= space;
    blocks = len >> 6;
    p = data + space;
    while ((int)blocks > 0) {
        MI_CpuCopyBytes(p, ctx->buf, 0x40);
        p += 0x40;
        ProcessBlock(ctx);
        blocks--;
    }
    if ((len & 0x3f) == 0) {
        return;
    }
    MI_CpuCopyBytes(p, ctx->buf, len & 0x3f);
}
