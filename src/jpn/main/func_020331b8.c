extern int DWC_CheckUserData(void *p);
extern int DWC_CheckHasProfile(void *p);
extern void func_02052bc4(void *p);
extern void func_020530e4(void *p, int v);
extern void func_020326f4(void *self);

typedef struct { char pad[0x40]; int unk40; } Inner;
typedef struct { int unk0; char pad4[0xdf0]; Inner inner; } Context;

int func_020331b8(Context *ctx) {
    Inner *inner = &ctx->inner;

    if (DWC_CheckUserData(&inner->unk40)) {
        if (DWC_CheckHasProfile(&inner->unk40)) {
            func_02052bc4(&inner->unk40);
            return 1;
        }
        func_02052bc4(&inner->unk40);
        return 0;
    }
    func_020530e4(&inner->unk40, ctx->unk0);
    func_02052bc4(&inner->unk40);
    func_020326f4(ctx);
    return 0;
}
