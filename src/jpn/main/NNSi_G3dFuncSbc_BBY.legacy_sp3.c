#include "../game/model_commands.h"
#include "../game/model_matrices.h"
#include "../game/billboard_commands.h"

#include "../game/dma.h"

#include <nitro/g3.h>
#include <nitro/mi.h>
#include <nitro/vec.h>
#include <nnsys/g3d_ge.h>
#include "../game/library_objects.h"

typedef unsigned char u8;
typedef unsigned int u32;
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
extern struct Mtx43 *G3d_GetInverseModelViewMatrix(void);
extern struct Mtx43 *G3d_GetModelViewMatrix(void);
struct MtxFx43;
extern struct MtxFx43 *NNS_G3dGlbGetInvV(void);
extern void MTX_Copy43To44_(struct Mtx43 *src, struct Mtx44 *dst);
extern void MTX_Concat44(Matrix44 *left, Matrix44 *right, Matrix44 *out);
extern int VEC_Mag(Vec3 *v);

void NNSi_G3dFuncSbc_BBY(G3dRenderState *render, int mode) {
    int restoreIndex, storeIndex;
    struct M44 matrix, modelView, camera;
    int commandSize = 2;
    int *position = gG3dBbyGeCommands.position, *scale = gG3dBbyGeCommands.scale;
    Vec3 *out = gG3dBbyGeCommands.rotation;
    int callbackTiming, skip;

    if (render->flags & 0x200) {
        if (mode == 0x40 || mode == 0x60) {
            commandSize++;
        }
        if (mode == 0x20 || mode == 0x60) {
            commandSize++;
        }
        render->pc += commandSize;
        return;
    }
    if (mode == 0x40 || mode == 0x60) {
        commandSize++;
        if (!(render->flags & 0x100)) {
            if (mode == 0x40) {
                restoreIndex = render->pc[2];
            } else {
                restoreIndex = render->pc[3];
            }
            NNS_G3dGeBufferOP_N(0x14, &restoreIndex, 1);
        }
    }
    if (render->callback[G3D_SBC_BBY] != 0) {
        callbackTiming = render->callbackTiming[G3D_SBC_BBY];
    } else {
        callbackTiming = 0;
    }
    if (callbackTiming == 1) {
        render->flags &= ~0x40;
        render->callback[G3D_SBC_BBY](render);
        if (render->callback[G3D_SBC_BBY] != 0) {
            callbackTiming = render->callbackTiming[G3D_SBC_BBY];
        } else {
            callbackTiming = 0;
        }
        skip = render->flags & 0x40;
    } else {
        skip = 0;
    }
    if (!(render->flags & 0x100) && !skip) {
        NNS_G3dGeFlushBuffer();
        *(volatile int *)GX_FIFO_ADDRESS = 0x151110;
        *(volatile int *)GX_FIFO_ADDRESS = 0;
        *(volatile int *)GX_FIFO_ADDRESS = 0;
        while (G3X_GetClipMtx(matrix.m) != 0) {
        }
        if (gG3dGlobal.flags & 1) {
            MTX_Copy43To44_(G3d_GetModelViewMatrix(), (struct Mtx44 *)&modelView);
            MTX_Concat44(&matrix.value, &modelView.value, &matrix.value);
        } else if (gG3dGlobal.flags & 2) {
            MTX_Copy43To44_((struct Mtx43 *)&gNNS_G3dGlb_CameraMtx, (struct Mtx44 *)&camera);
            MTX_Concat44(&matrix.value, &camera.value, &matrix.value);
        }
        position[0] = matrix.m[12];
        position[1] = matrix.m[13];
        position[2] = matrix.m[14];
        scale[0] = VEC_Mag(&matrix.rows[0].axis);
        scale[1] = VEC_Mag(&matrix.rows[1].axis);
        scale[2] = VEC_Mag(&matrix.rows[2].axis);
        if (matrix.m[5] != 0 || matrix.m[6] != 0) {
            VEC_Normalize(&matrix.rows[1].axis, &out[1]);
            out[2].y = -out[1].z;
            out[2].z = out[1].y;
        } else {
            VEC_Normalize(&matrix.rows[2].axis, &out[2]);
            out[1].z = -out[2].y;
            out[1].y = out[2].z;
        }
        if (gG3dGlobal.flags & 1) {
            *(volatile int *)GX_FIFO_ADDRESS = 0x171012;
            MIi_CpuSend32(gG3dBbyGeCommands.popAndMode, (void *)GX_FIFO_ADDRESS, 8);
            MIi_CpuSend32(G3d_GetInverseModelViewMatrix(), (void *)GX_FIFO_ADDRESS, 0x30);
            *(volatile int *)GX_FIFO_ADDRESS = 0x1b19;
            MIi_CpuSend32(gG3dBbyGeCommands.rotation, (void *)GX_FIFO_ADDRESS, 0x3c);
        } else if (gG3dGlobal.flags & 2) {
            *(volatile int *)GX_FIFO_ADDRESS = 0x171012;
            MIi_CpuSend32(gG3dBbyGeCommands.popAndMode, (void *)GX_FIFO_ADDRESS, 8);
            MIi_CpuSend32(NNS_G3dGlbGetInvV(), (void *)GX_FIFO_ADDRESS, 0x30);
            *(volatile int *)GX_FIFO_ADDRESS = 0x1b19;
            MIi_CpuSend32(gG3dBbyGeCommands.rotation, (void *)GX_FIFO_ADDRESS, 0x3c);
        } else {
            MIi_CpuSend32(&gG3dBbyGeCommands, (void *)GX_FIFO_ADDRESS, 0x48);
        }
    }
    if (callbackTiming == 3) {
        render->flags &= ~0x40;
        render->callback[G3D_SBC_BBY](render);
        skip = render->flags & 0x40;
    } else {
        skip = 0;
    }
    if (mode == 0x20 || mode == 0x60) {
        commandSize++;
        if (!skip && !(render->flags & 0x100)) {
            storeIndex = render->pc[2];
            NNS_G3dGeBufferOP_N(0x13, &storeIndex, 1);
        }
    }
    render->pc += commandSize;
}
