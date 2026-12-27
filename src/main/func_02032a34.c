/* func_02032a34: a callback of the func_02032xxx context. Unless Wifi_CaptureError refuses, keep a1 and
 * the present value of func_020459b4, fetch the 64-bit value of DWC_CreateFriendKey and, if it is not
 * zero, register the next three callbacks and call the context's own one with a1. */
typedef struct {
    int  unk0;
    int  unk4;
    int  unk8;
    char padc[0x40 - 0xc];
    char unk40[0x7c];
} Inner;

typedef struct Ctx02032a34 {
    char  pad0[0xdfc];
    Inner inner;
    int   unkeb8;
    char  padebc[0xee4 - 0xebc];
    void (*unkee4)(int);
} Ctx02032a34;

extern int   Wifi_CaptureError(void *ctx);
extern void *func_020459b4(void);
extern long long DWC_CreateFriendKey(void *self);
extern int   func_0204965c(int a0, int a1);
extern int func_020336cc(void *ctx);
extern int   func_02049634(int a0, int a1);

extern void func_02032864(void *arg, void *ctx);
extern void func_02032c14(int a, int b, void *ctx, int d);
extern void func_02032a18(int a, int b, int c, int d, void *ctx);

void func_02032a34(int a0, int a1, Ctx02032a34 *ctx) {
    Inner *inner;
    long long value;
    int low;

    if (Wifi_CaptureError(ctx) != 0) {
        return;
    }
    inner = &ctx->inner;
    inner->unk8 = a1;
    ctx->unkeb8 = (int)func_020459b4();
    value = DWC_CreateFriendKey(inner->unk40);
    ctx->inner.unk0 = (int)value;
    inner->unk4 = (int)(value >> 32);
    low = ctx->inner.unk0;
    if ((int)(value >> 32) == 0 && low == 0) {
        return;
    }
    func_0204965c((int)func_02032864, (int)ctx);
    func_020336cc(ctx);
    func_02049634((int)func_02032c14, (int)func_02032a18);
    if (ctx->unkee4 != 0) {
        ctx->unkee4(a1);
    }
}
