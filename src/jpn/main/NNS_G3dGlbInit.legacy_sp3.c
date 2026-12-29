#include "../game/model_projection.h"
#include "../game/model_globals.h"
#include "../game/model_matrices.h"

struct Mtx33;
struct Mtx43;
struct Mtx44;
extern void MTX_Identity33_(struct Mtx33 *mtx);
extern void MTX_Identity43_(struct Mtx43 *mtx);
extern void MTX_Identity44_(struct Mtx44 *dst);

void NNS_G3dGlbInit(void) {
    gG3dGlobal.words[0] = 0x17101610;
    gG3dGlobal.words[1] = 0;
    gG3dGlobal.words[0x48 / 4] = 2;
    gG3dGlobal.words[0x7c / 4] = 0x32323232;
    gG3dGlobal.words[0x90 / 4] = 0x60293130;
    gG3dGlobal.words[0xa4 / 4] = 0x33333333;
    gG3dGlobal.words[0xb8 / 4] = 0x002a1b19;
    MTX_Identity43_((struct Mtx43 *)&gNNS_G3dGlb_CameraMtx);
    MTX_Identity44_(&gG3dGlobal_ProjectionMatrix);
    gG3dGlobal.words[0x80 / 4] = 0x2d8b62d8;
    gG3dGlobal.words[0x84 / 4] = 0x40000200;
    gG3dGlobal.words[0x88 / 4] = 0x800001ff;
    gG3dGlobal.words[0x8c / 4] = 0xc0080000;
    gG3dGlobal.diffAmb = 0x4210c210;
    gG3dGlobal.specEmi = 0x4210c210;
    gG3dGlobal.polygonAttr = 0x001f008f;
    gG3dGlobal.words[0xa0 / 4] = 0xbfff0000;
    gG3dGlobal.words[0xa8 / 4] = 0x00007fff;
    gG3dGlobal.words[0xac / 4] = 0x4000001f;
    gG3dGlobal.words[0xb0 / 4] = 0x800003e0;
    gG3dGlobal.words[0xb4 / 4] = 0xc0007c00;
    gG3dGlobal.words[0xe0 / 4] = 0;
    gG3dGlobal.words[0xe4 / 4] = 0;
    gG3dGlobal.words[0xe8 / 4] = 0;
    MTX_Identity33_((struct Mtx33 *)&gG3dGlobal_ModelRotation);
    gG3dGlobal.scaleX = 0x1000;
    gG3dGlobal.scaleY = 0x1000;
    gG3dGlobal.scaleZ = 0x1000;
    gG3dGlobal.texImageParam = 0;
    gG3dGlobal.flags = 0;
    gG3dGlobal.tail[(0x248 - 0x100) / 4] = 0;
    gG3dGlobal.tail[(0x244 - 0x100) / 4] = 0;
    gG3dGlobal.tail[(0x240 - 0x100) / 4] = 0;
    gG3dGlobal.tail[(0x254 - 0x100) / 4] = 0;
    gG3dGlobal.tail[(0x24c - 0x100) / 4] = 0;
    gG3dGlobal.tail[(0x250 - 0x100) / 4] = 0x1000;
    gG3dGlobal.tail[(0x25c - 0x100) / 4] = 0;
    gG3dGlobal.tail[(0x258 - 0x100) / 4] = 0;
    gG3dGlobal.tail[(0x260 - 0x100) / 4] = -0x1000;
}
