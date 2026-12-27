#include <nitro/g3.h>
#include <nitro/mi.h>
#include <nnsys/g3d_ge.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef struct {
    u8 pad[0xfc];
    u32 f_fc;
} state_021a18b8_t;
struct M44 {
    int m[16];
};
struct Mtx43;
struct Mtx44;
struct Context {
    u8 *pc;
    int pad4;
    u32 flags;
    u8 padc[0x1c];
    void (*callback)(struct Context *);
    u8 pad2c[0x67];
    u8 stage;
};
extern state_021a18b8_t gG3dGlobal;
extern int data_021a1904;
extern int data_02102280[3], data_0210228c[3];
extern int data_02102250[], data_02102254[], data_0210225c[];
extern state_021a18b8_t *func_020820b8(void);
extern state_021a18b8_t *func_020820f8(void);
extern int *NNS_G3dGlbGetInvV(void);
extern void MTX_Copy43To44_(struct Mtx43 *src, struct Mtx44 *dst);
extern void MTX_Concat44(struct M44 *left, struct M44 *right, struct M44 *out);
extern int VEC_Mag(int *v);

void NNSi_G3dFuncSbc_BB(struct Context *ctx, int mode) {
    int n = 2;
    int *pos = data_02102280;
    int *scale = data_0210228c;
    int stage, handled;
    int arg0, arg1;
    struct M44 matrix, temp0, temp1;

    if (ctx->flags & 0x200) {
        if (mode == 0x40 || mode == 0x60) {
            n++;
        }
        if (mode == 0x20 || mode == 0x60) {
            n++;
        }
        ctx->pc += n;
        return;
    }
    if (mode == 0x40 || mode == 0x60) {
        n++;
        if (!(ctx->flags & 0x100)) {
            if (mode == 0x40) {
                arg0 = ctx->pc[2];
            } else {
                arg0 = ctx->pc[3];
            }
            NNS_G3dGeBufferOP_N(0x14, &arg0, 1);
        }
    }
    stage = ctx->callback ? ctx->stage : 0;
    if (stage == 1) {
        ctx->flags &= ~0x40;
        ctx->callback(ctx);
        stage = ctx->callback ? ctx->stage : 0;
        handled = ctx->flags & 0x40;
    } else {
        handled = 0;
    }
    if (!(ctx->flags & 0x100) && !handled) {
        NNS_G3dGeFlushBuffer();
        *(volatile u32 *)0x04000400 = 0x151110;
        *(volatile u32 *)0x04000400 = 0;
        *(volatile u32 *)0x04000400 = 0;
        while (G3X_GetClipMtx(matrix.m) != 0) {
        }
        if (gG3dGlobal.f_fc & 1) {
            MTX_Copy43To44_((struct Mtx43 *)func_020820f8(), (struct Mtx44 *)& temp0);
            MTX_Concat44(&matrix, &temp0, &matrix);
        } else if (gG3dGlobal.f_fc & 2) {
            MTX_Copy43To44_((struct Mtx43 *)& data_021a1904, (struct Mtx44 *)& temp1);
            MTX_Concat44(&matrix, &temp1, &matrix);
        }
        pos[0] = matrix.m[12];
        pos[1] = matrix.m[13];
        pos[2] = matrix.m[14];
        scale[0] = VEC_Mag(matrix.m);
        scale[1] = VEC_Mag(&matrix.m[4]);
        scale[2] = VEC_Mag(&matrix.m[8]);
        if (gG3dGlobal.f_fc & 1) {
            *(volatile u32 *)0x04000400 = 0x171012;
            MIi_CpuSend32(data_02102254, (void *)0x04000400, 8);
            MIi_CpuSend32(func_020820b8(), (void *)0x04000400, 0x30);
            *(volatile u32 *)0x04000400 = 0x1b19;
            MIi_CpuSend32(data_0210225c, (void *)0x04000400, 0x3c);
        } else if (gG3dGlobal.f_fc & 2) {
            *(volatile u32 *)0x04000400 = 0x171012;
            MIi_CpuSend32(data_02102254, (void *)0x04000400, 8);
            MIi_CpuSend32(NNS_G3dGlbGetInvV(), (void *)0x04000400, 0x30);
            *(volatile u32 *)0x04000400 = 0x1b19;
            MIi_CpuSend32(data_0210225c, (void *)0x04000400, 0x3c);
        } else {
            MIi_CpuSend32(data_02102250, (void *)0x04000400, 0x48);
        }
    }
    if (stage == 3) {
        ctx->flags &= ~0x40;
        ctx->callback(ctx);
        handled = ctx->flags & 0x40;
    } else {
        handled = 0;
    }
    if (mode == 0x20 || mode == 0x60) {
        n++;
        if (!handled && !(ctx->flags & 0x100)) {
            arg1 = ctx->pc[2];
            NNS_G3dGeBufferOP_N(0x13, &arg1, 1);
        }
    }
    ctx->pc += n;
}
