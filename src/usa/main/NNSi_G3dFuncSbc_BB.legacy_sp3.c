#include <nitro/g3.h>
#include <nitro/mi.h>
#include <nnsys/g3d_ge.h>
#include "../game/library_objects.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef struct {
    u8 pad[0xfc];
    u32 f_fc;
} state_021a18b8_t;
#include "game/matrix44.h"

struct M44 {
    union {
        Matrix44 value;
        int m[16];
        struct { Vec3 axis; int w; } rows[4];
    };
};
struct Mtx43;
struct Mtx44;
extern state_021a18b8_t gG3dGlobal;
extern int gNNS_G3dGlb_CameraMtx;
extern int gG3dBillboardPosition[3], gG3dBillboardScale[3];
extern int gG3dBillboardCommands[], gG3dBillboardCommands_PopAndMode[], gG3dBillboardRotation[];
extern struct Mtx43 *G3d_GetInverseModelViewMatrix(void);
extern struct Mtx43 *G3d_GetModelViewMatrix(void);
struct MtxFx43;
extern struct MtxFx43 *NNS_G3dGlbGetInvV(void);
extern void MTX_Copy43To44_(struct Mtx43 *src, struct Mtx44 *dst);
extern void MTX_Concat44(Matrix44 *left, Matrix44 *right, Matrix44 *out);
extern int VEC_Mag(Vec3 *v);

void NNSi_G3dFuncSbc_BB(G3dRenderState *ctx, int mode) {
    int n = 2;
    int *pos = gG3dBillboardPosition;
    int *scale = gG3dBillboardScale;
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
    stage = ctx->callback[G3D_SBC_BB] ? ctx->callbackTiming[G3D_SBC_BB] : 0;
    if (stage == 1) {
        ctx->flags &= ~0x40;
        ctx->callback[G3D_SBC_BB](ctx);
        stage = ctx->callback[G3D_SBC_BB] ? ctx->callbackTiming[G3D_SBC_BB] : 0;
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
            MTX_Copy43To44_(G3d_GetModelViewMatrix(), (struct Mtx44 *)& temp0);
            MTX_Concat44(&matrix.value, &temp0.value, &matrix.value);
        } else if (gG3dGlobal.f_fc & 2) {
            MTX_Copy43To44_((struct Mtx43 *)& gNNS_G3dGlb_CameraMtx, (struct Mtx44 *)& temp1);
            MTX_Concat44(&matrix.value, &temp1.value, &matrix.value);
        }
        pos[0] = matrix.m[12];
        pos[1] = matrix.m[13];
        pos[2] = matrix.m[14];
        scale[0] = VEC_Mag(&matrix.rows[0].axis);
        scale[1] = VEC_Mag(&matrix.rows[1].axis);
        scale[2] = VEC_Mag(&matrix.rows[2].axis);
        if (gG3dGlobal.f_fc & 1) {
            *(volatile u32 *)0x04000400 = 0x171012;
            MIi_CpuSend32(gG3dBillboardCommands_PopAndMode, (void *)0x04000400, 8);
            MIi_CpuSend32(G3d_GetInverseModelViewMatrix(), (void *)0x04000400, 0x30);
            *(volatile u32 *)0x04000400 = 0x1b19;
            MIi_CpuSend32(gG3dBillboardRotation, (void *)0x04000400, 0x3c);
        } else if (gG3dGlobal.f_fc & 2) {
            *(volatile u32 *)0x04000400 = 0x171012;
            MIi_CpuSend32(gG3dBillboardCommands_PopAndMode, (void *)0x04000400, 8);
            MIi_CpuSend32(NNS_G3dGlbGetInvV(), (void *)0x04000400, 0x30);
            *(volatile u32 *)0x04000400 = 0x1b19;
            MIi_CpuSend32(gG3dBillboardRotation, (void *)0x04000400, 0x3c);
        } else {
            MIi_CpuSend32(gG3dBillboardCommands, (void *)0x04000400, 0x48);
        }
    }
    if (stage == 3) {
        ctx->flags &= ~0x40;
        ctx->callback[G3D_SBC_BB](ctx);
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
