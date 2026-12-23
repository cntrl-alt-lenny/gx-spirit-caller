/* func_02033224: run func_020530e4 and func_02052bc4 on the object at +0x40 of the inner structure,
 * then func_02032718 on the whole context. */
extern void func_020530e4(void *, int);
extern void func_02052bc4(void *);
extern void func_02032718(void *);

typedef struct { char pad[0x40]; int unk40; } Inner;
typedef struct { int unk0; char pad4[0xdf0]; Inner inner; } Context;

void func_02033224(Context *ctx) {
    Inner *inner = &ctx->inner;

    func_020530e4(&inner->unk40, ctx->unk0);
    func_02052bc4(&inner->unk40);
    func_02032718(ctx);
}
