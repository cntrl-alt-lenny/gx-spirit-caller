#include "../game/geometry_commands.h"

#include "../game/display_tables.h"

#include <nitro/g3.h>
#include <nitro/mi.h>
#include <nnsys/g3d_ge.h>
#include "../game/library_objects.h"

typedef unsigned char u8;
typedef unsigned int u32;
#include "../game/dma.h"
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
extern G3dGlobal gG3dGlobal;
extern int gNNS_G3dGlb_CameraMtx;
extern int gG3dBillboardPosition[3], gG3dBillboardScale[3];
extern struct Mtx43 *G3d_GetInverseModelViewMatrix(void);
extern struct Mtx43 *G3d_GetModelViewMatrix(void);
struct MtxFx43;
extern struct MtxFx43 *NNS_G3dGlbGetInvV(void);
extern void MTX_Copy43To44_(struct Mtx43 *src, struct Mtx44 *dst);
extern void MTX_Concat44(Matrix44 *left, Matrix44 *right, Matrix44 *out);
extern int VEC_Mag(Vec3 *v);

/* Extract the translation and axis lengths before applying the billboard rotation. */
void NNSi_G3dFuncSbc_BB(G3dRenderState *ctx, int mode) {
    int commandSize = 2;
    int *pos = gG3dBillboardPosition;
    int *scale = gG3dBillboardScale;
    int stage, handled;
    int restoreSlot, storeSlot;
    struct M44 matrix, modelView, camera;

    if (ctx->flags & G3D_STATE_SKIP_DRAWING) {
        if (mode == 0x40 || mode == 0x60) {
            commandSize++;
        }
        if (mode == 0x20 || mode == 0x60) {
            commandSize++;
        }
        ctx->pc += commandSize;
        return;
    }
    if (mode == 0x40 || mode == 0x60) {
        commandSize++;
        if (!(ctx->flags & G3D_STATE_NO_GE_COMMANDS)) {
            if (mode == 0x40) {
                restoreSlot = ctx->pc[2];
            } else {
                restoreSlot = ctx->pc[3];
            }
            NNS_G3dGeBufferOP_N(0x14, &restoreSlot, 1);
        }
    }
    stage = ctx->callback[G3D_SBC_BB] ? ctx->callbackTiming[G3D_SBC_BB] : 0;
    if (stage == 1) {
        ctx->flags &= ~G3D_STATE_SKIP;
        ctx->callback[G3D_SBC_BB](ctx);
        stage = ctx->callback[G3D_SBC_BB] ? ctx->callbackTiming[G3D_SBC_BB] : 0;
        handled = ctx->flags & G3D_STATE_SKIP;
    } else {
        handled = 0;
    }
    if (!(ctx->flags & G3D_STATE_NO_GE_COMMANDS) && !handled) {
        NNS_G3dGeFlushBuffer();
        *(volatile u32 *)GX_FIFO_ADDRESS = 0x151110;
        *(volatile u32 *)GX_FIFO_ADDRESS = 0;
        *(volatile u32 *)GX_FIFO_ADDRESS = 0;
        while (G3X_GetClipMtx(matrix.m) != 0) {
        }
        if (gG3dGlobal.flags & 1) {
            MTX_Copy43To44_(G3d_GetModelViewMatrix(), (struct Mtx44 *)&modelView);
            MTX_Concat44(&matrix.value, &modelView.value, &matrix.value);
        } else if (gG3dGlobal.flags & 2) {
            MTX_Copy43To44_((struct Mtx43 *)&gNNS_G3dGlb_CameraMtx, (struct Mtx44 *)&camera);
            MTX_Concat44(&matrix.value, &camera.value, &matrix.value);
        }
        pos[0] = matrix.m[12];
        pos[1] = matrix.m[13];
        pos[2] = matrix.m[14];
        scale[0] = VEC_Mag(&matrix.rows[0].axis);
        scale[1] = VEC_Mag(&matrix.rows[1].axis);
        scale[2] = VEC_Mag(&matrix.rows[2].axis);
        if (gG3dGlobal.flags & 1) {
            *(volatile u32 *)GX_FIFO_ADDRESS = 0x171012;
            MIi_CpuSend32(gG3dBillboardCommands_PopAndMode, (void *)GX_FIFO_ADDRESS, 8);
            MIi_CpuSend32(G3d_GetInverseModelViewMatrix(), (void *)GX_FIFO_ADDRESS, 0x30);
            *(volatile u32 *)GX_FIFO_ADDRESS = 0x1b19;
            MIi_CpuSend32(gG3dBillboardRotation, (void *)GX_FIFO_ADDRESS, 0x3c);
        } else if (gG3dGlobal.flags & 2) {
            *(volatile u32 *)GX_FIFO_ADDRESS = 0x171012;
            MIi_CpuSend32(gG3dBillboardCommands_PopAndMode, (void *)GX_FIFO_ADDRESS, 8);
            MIi_CpuSend32(NNS_G3dGlbGetInvV(), (void *)GX_FIFO_ADDRESS, 0x30);
            *(volatile u32 *)GX_FIFO_ADDRESS = 0x1b19;
            MIi_CpuSend32(gG3dBillboardRotation, (void *)GX_FIFO_ADDRESS, 0x3c);
        } else {
            MIi_CpuSend32(&gG3dBillboardCommands, (void *)GX_FIFO_ADDRESS, 0x48);
        }
    }
    if (stage == 3) {
        ctx->flags &= ~G3D_STATE_SKIP;
        ctx->callback[G3D_SBC_BB](ctx);
        handled = ctx->flags & G3D_STATE_SKIP;
    } else {
        handled = 0;
    }
    if (mode == 0x20 || mode == 0x60) {
        commandSize++;
        if (!handled && !(ctx->flags & G3D_STATE_NO_GE_COMMANDS)) {
            storeSlot = ctx->pc[2];
            NNS_G3dGeBufferOP_N(0x13, &storeSlot, 1);
        }
    }
    ctx->pc += commandSize;
}
