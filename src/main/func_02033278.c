/* func_02033278: run func_02053158 and func_02052c38 on the object at +0x40 of the inner structure,
 * then func_0203276c on the whole context. */
extern void func_02053158(void *, int);
extern void func_02052c38(void *);
extern void func_0203276c(void *);

typedef struct { char pad[0x40]; int unk40; } Inner;
typedef struct { int unk0; char pad4[0xdf8]; Inner inner; } Context;

void func_02033278(Context *ctx) {
    Inner *inner = &ctx->inner;

    func_02053158(&inner->unk40, ctx->unk0);
    func_02052c38(&inner->unk40);
    func_0203276c(ctx);
}
