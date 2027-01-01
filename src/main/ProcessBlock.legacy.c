#include "game/system_values.h"

typedef unsigned int u32;
#define ROT(x,n) (((x) << (n)) | ((x) >> (32-(n))))
#define F(x,y,z) (((x)&(y)) | (~(x)&(z)))
#define G(x,y,z) (((x)&(z)) | ((y)&~(z)))
#define H(x,y,z) ((x)^(y)^(z))
#define I(x,y,z) ((y)^((x)|~(z)))
#define STEP(f,a,b,c,d,x,k,s) { u32 constant = k; u32 t = constant + (x + (a + f(b,c,d))); a = b + ROT(t,s); }

#include "game/digest_state.h"

/* Adds the block of 64 bytes in ctx->buf to an MD5 state; a to d, x and the functions F to I are
 * named as in the standard. */
void ProcessBlock(Md5Context *ctx) {
    const u32 *idx;
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 *x;
    const u32 *k;
    u32 *p;
    int i;

    x = (u32 *)ctx->buf;
    a = ctx->state[0];
    b = ctx->state[1];
    c = ctx->state[2];
    d = ctx->state[3];
    k = gMd5SineTable;
    p = x;
    for (i = 0; i < 4; i++) {
        STEP(F, a, b, c, d, *p++, *k++, 7);
        STEP(F, d, a, b, c, *p++, *k++, 12);
        STEP(F, c, d, a, b, *p++, *k++, 17);
        STEP(F, b, c, d, a, *p++, *k++, 22);
    }
    idx = gMd5WordIndexTable;
    for (i = 0; i < 4; i++) {
        STEP(G, a, b, c, d, x[*idx++], *k++, 5);
        STEP(G, d, a, b, c, x[*idx++], *k++, 9);
        STEP(G, c, d, a, b, x[*idx++], *k++, 14);
        STEP(G, b, c, d, a, x[*idx++], *k++, 20);
    }
    for (i = 0; i < 4; i++) {
        STEP(H, a, b, c, d, x[*idx++], *k++, 4);
        STEP(H, d, a, b, c, x[*idx++], *k++, 11);
        STEP(H, c, d, a, b, x[*idx++], *k++, 16);
        STEP(H, b, c, d, a, x[*idx++], *k++, 23);
    }
    for (i = 0; i < 4; i++) {
        STEP(I, a, b, c, d, x[*idx++], *k++, 6);
        STEP(I, d, a, b, c, x[*idx++], *k++, 10);
        STEP(I, c, d, a, b, x[*idx++], *k++, 15);
        STEP(I, b, c, d, a, x[*idx++], *k++, 21);
    }
    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
}
