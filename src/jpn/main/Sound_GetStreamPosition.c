/* The position of a stream in milliseconds (guess): the word at 0x20 of f_78 times 1000, divided by the
 * halfword at 0x1c of f_74. 0 without a stream; 1 if bit 0x4000 of f_b0 is clear or the result is 0. */

extern int _u32_div_f(int a, int b);

typedef struct Ctx_0203c650 {
    char           _pad0[0x74];
    unsigned char *f_74;         /* +0x74 */
    int           *f_78;         /* +0x78 */
    char           _pad1[0x34];  /* 0x7c..0xb0 */
    unsigned short f_b0;         /* +0xb0 */
} Ctx_0203c650;

int Sound_GetStreamPosition(Ctx_0203c650 *ctx) {
    int r;
    if (ctx == 0) return 0;
    if ((ctx->f_b0 & 0x4000) == 0) return 1;
    r = _u32_div_f(ctx->f_78[8] * 1000, *(unsigned short *)(ctx->f_74 + 0x1c));
    if (r == 0) return 1;
    return r;
}
