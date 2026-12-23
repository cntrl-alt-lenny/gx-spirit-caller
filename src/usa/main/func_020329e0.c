/* func_020329e0: a callback of the func_02032xxx context. Unless func_0203347c refuses, keep a1 and
 * the present value of func_0204590c, fetch the 64-bit value of DWC_CreateFriendKey and, if it is not
 * zero, register the next three callbacks and call the context's own one with a1. */
typedef struct {
    int  unk0;
    int  unk4;
    int  unk8;
    char padc[0x40 - 0xc];
    char unk40[0x7c];
} Inner;

typedef struct Ctx02032a34 {
    char  pad0[0xdf4];
    Inner inner;
    int   unkeb0;
    char  padeb4[0xedc - 0xeb4];
    void (*unkedc)(int);
} Ctx02032a34;

extern int   func_0203347c(void *ctx);
extern void *func_0204590c(void);
extern long long DWC_CreateFriendKey(void *p);
extern int   func_020495e8(int a0, int a1);
extern void  func_0203367c(void *ctx);
extern int   func_020495c0(int a0, int a1);

extern void func_02032810(void);
extern void func_02032bc0(void);
extern void func_020329c4(void);

void func_020329e0(int a0, int a1, Ctx02032a34 *ctx) {
    Inner *inner;
    long long value;
    int low;

    if (func_0203347c(ctx) != 0) {
        return;
    }
    inner = &ctx->inner;
    inner->unk8 = a1;
    ctx->unkeb0 = (int)func_0204590c();
    value = DWC_CreateFriendKey(inner->unk40);
    ctx->inner.unk0 = (int)value;
    inner->unk4 = (int)(value >> 32);
    low = ctx->inner.unk0;
    if ((int)(value >> 32) == 0 && low == 0) {
        return;
    }
    func_020495e8((int)func_02032810, (int)ctx);
    func_0203367c(ctx);
    func_020495c0((int)func_02032bc0, (int)func_020329c4);
    if (ctx->unkedc != 0) {
        ctx->unkedc(a1);
    }
}
