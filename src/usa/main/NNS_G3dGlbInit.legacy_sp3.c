#include "../game/model_matrices.h"

struct Mtx33;
struct Mtx43;
struct Mtx44;
extern void MTX_Identity33_(struct Mtx33 *mtx);
extern void MTX_Identity43_(struct Mtx43 *mtx);
extern void MTX_Identity44_(struct Mtx44 *dst);
extern struct Mtx43 gNNS_G3dGlb_CameraMtx;
extern struct Mtx44 gG3dGlobal_ProjectionMatrix;
extern unsigned int gG3dGlobal[];

void NNS_G3dGlbInit(void) {
    gG3dGlobal[0] = 0x17101610;
    gG3dGlobal[1] = 0;
    gG3dGlobal[0x48/4] = 2;
    gG3dGlobal[0x7c/4] = 0x32323232;
    gG3dGlobal[0x90/4] = 0x60293130;
    gG3dGlobal[0xa4/4] = 0x33333333;
    gG3dGlobal[0xb8/4] = 0x002a1b19;
    MTX_Identity43_(&gNNS_G3dGlb_CameraMtx);
    MTX_Identity44_(&gG3dGlobal_ProjectionMatrix);
    gG3dGlobal[0x80/4] = 0x2d8b62d8;
    gG3dGlobal[0x84/4] = 0x40000200;
    gG3dGlobal[0x88/4] = 0x800001ff;
    gG3dGlobal[0x8c/4] = 0xc0080000;
    gG3dGlobal[0x94/4] = 0x4210c210;
    gG3dGlobal[0x98/4] = 0x4210c210;
    gG3dGlobal[0x9c/4] = 0x001f008f;
    gG3dGlobal[0xa0/4] = 0xbfff0000;
    gG3dGlobal[0xa8/4] = 0x00007fff;
    gG3dGlobal[0xac/4] = 0x4000001f;
    gG3dGlobal[0xb0/4] = 0x800003e0;
    gG3dGlobal[0xb4/4] = 0xc0007c00;
    gG3dGlobal[0xe0/4] = 0;
    gG3dGlobal[0xe4/4] = 0;
    gG3dGlobal[0xe8/4] = 0;
    MTX_Identity33_((struct Mtx33 *)&gG3dGlobal_ModelRotation);
    gG3dGlobal[0xec/4] = 0x1000;
    gG3dGlobal[0xf0/4] = 0x1000;
    gG3dGlobal[0xf4/4] = 0x1000;
    gG3dGlobal[0xf8/4] = 0;
    gG3dGlobal[0xfc/4] = 0;
    gG3dGlobal[0x248/4] = 0;
    gG3dGlobal[0x244/4] = 0;
    gG3dGlobal[0x240/4] = 0;
    gG3dGlobal[0x254/4] = 0;
    gG3dGlobal[0x24c/4] = 0;
    gG3dGlobal[0x250/4] = 0x1000;
    gG3dGlobal[0x25c/4] = 0;
    gG3dGlobal[0x258/4] = 0;
    gG3dGlobal[0x260/4] = -0x1000;
}
