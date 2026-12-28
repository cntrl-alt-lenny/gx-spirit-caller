#include <nitro/g3.h>
#include <nitro/mi.h>
#include <nitro/vec.h>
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
extern union { int m[15]; Vec3 axes[3]; } gG3dBillboardYRotation;
struct Mtx43;
struct Mtx44;
extern state_021a18b8_t gG3dGlobal;
extern int gNNS_G3dGlb_CameraMtx[];
extern int gG3dBbyGeCommands[], gG3dBbyPopAndModeParams[], gG3dBillboardYCommands_Position[], gG3dBbyScale[];
extern struct Mtx43 *G3d_GetInverseModelViewMatrix(void);
extern struct Mtx43 *G3d_GetModelViewMatrix(void);
struct MtxFx43;
extern struct MtxFx43 *NNS_G3dGlbGetInvV(void);
extern void MTX_Copy43To44_(struct Mtx43 *src, struct Mtx44 *dst);
extern void MTX_Concat44(Matrix44 *left, Matrix44 *right, Matrix44 *out);
extern int VEC_Mag(Vec3 *v);

void NNSi_G3dFuncSbc_BBY(G3dRenderState *o, int mode) {
    int a, b;
    struct M44 matrix, tmp1, tmp2;
    int n = 2;
    int *pos = gG3dBillboardYCommands_Position, *scale = gG3dBbyScale;
    Vec3 *out = gG3dBillboardYRotation.axes;
    int state, busy;

    if (o->flags & 0x200) {
        if (mode == 0x40 || mode == 0x60) {
            n++;
        }
        if (mode == 0x20 || mode == 0x60) {
            n++;
        }
        o->pc += n;
        return;
    }
    if (mode == 0x40 || mode == 0x60) {
        n++;
        if (!(o->flags & 0x100)) {
            if (mode == 0x40) {
                a = o->pc[2];
            } else {
                a = o->pc[3];
            }
            NNS_G3dGeBufferOP_N(0x14, &a, 1);
        }
    }
    if (o->callback[G3D_SBC_BBY] != 0) {
        state = o->callbackTiming[G3D_SBC_BBY];
    } else {
        state = 0;
    }
    if (state == 1) {
        o->flags &= ~0x40;
        o->callback[G3D_SBC_BBY](o);
        if (o->callback[G3D_SBC_BBY] != 0) {
            state = o->callbackTiming[G3D_SBC_BBY];
        } else {
            state = 0;
        }
        busy = o->flags & 0x40;
    } else {
        busy = 0;
    }
    if (!(o->flags & 0x100) && !busy) {
        NNS_G3dGeFlushBuffer();
        *(volatile int *)0x04000400 = 0x151110;
        *(volatile int *)0x04000400 = 0;
        *(volatile int *)0x04000400 = 0;
        while (G3X_GetClipMtx(matrix.m) != 0) {
        }
        if (gG3dGlobal.f_fc & 1) {
            MTX_Copy43To44_(G3d_GetModelViewMatrix(), (struct Mtx44 *)& tmp1);
            MTX_Concat44(&matrix.value, &tmp1.value, &matrix.value);
        } else if (gG3dGlobal.f_fc & 2) {
            MTX_Copy43To44_((struct Mtx43 *)gNNS_G3dGlb_CameraMtx, (struct Mtx44 *)& tmp2);
            MTX_Concat44(&matrix.value, &tmp2.value, &matrix.value);
        }
        pos[0] = matrix.m[12];
        pos[1] = matrix.m[13];
        pos[2] = matrix.m[14];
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
        if (gG3dGlobal.f_fc & 1) {
            *(volatile int *)0x04000400 = 0x171012;
            MIi_CpuSend32(gG3dBbyPopAndModeParams, (void *)0x04000400, 8);
            MIi_CpuSend32(G3d_GetInverseModelViewMatrix(), (void *)0x04000400, 0x30);
            *(volatile int *)0x04000400 = 0x1b19;
            MIi_CpuSend32(gG3dBillboardYRotation.m, (void *)0x04000400, 0x3c);
        } else if (gG3dGlobal.f_fc & 2) {
            *(volatile int *)0x04000400 = 0x171012;
            MIi_CpuSend32(gG3dBbyPopAndModeParams, (void *)0x04000400, 8);
            MIi_CpuSend32(NNS_G3dGlbGetInvV(), (void *)0x04000400, 0x30);
            *(volatile int *)0x04000400 = 0x1b19;
            MIi_CpuSend32(gG3dBillboardYRotation.m, (void *)0x04000400, 0x3c);
        } else {
            MIi_CpuSend32(gG3dBbyGeCommands, (void *)0x04000400, 0x48);
        }
    }
    if (state == 3) {
        o->flags &= ~0x40;
        o->callback[G3D_SBC_BBY](o);
        busy = o->flags & 0x40;
    } else {
        busy = 0;
    }
    if (mode == 0x20 || mode == 0x60) {
        n++;
        if (!busy && !(o->flags & 0x100)) {
            b = o->pc[2];
            NNS_G3dGeBufferOP_N(0x13, &b, 1);
        }
    }
    o->pc += n;
}
