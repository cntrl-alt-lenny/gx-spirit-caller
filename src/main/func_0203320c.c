extern int DWC_CheckUserData(void *p);
extern int DWC_CheckHasProfile(void *self);
extern void func_02052c38(void *p);
extern void func_02053158(void *p, int v);
extern int func_02032748(void *self);

typedef struct { char pad[0x40]; int unk40; } Inner;
typedef struct { int unk0; char pad4[0xdf8]; Inner inner; } Context;

int func_0203320c(Context *ctx) {
    Inner *inner = &ctx->inner;

    if (DWC_CheckUserData(&inner->unk40)) {
        if (DWC_CheckHasProfile(&inner->unk40)) {
            func_02052c38(&inner->unk40);
            return 1;
        }
        func_02052c38(&inner->unk40);
        return 0;
    }
    func_02053158(&inner->unk40, ctx->unk0);
    func_02052c38(&inner->unk40);
    func_02032748(ctx);
    return 0;
}
