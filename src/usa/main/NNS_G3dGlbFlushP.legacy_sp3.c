#include <nnsys/g3d_ge.h>

#include "../game/library_objects.h"

extern G3dGlobal gG3dGlobal;

void NNS_G3dGlbFlushP(void) {
    int *p = (int *)&gG3dGlobal;
    int type = *p++;

    NNS_G3dGeBufferOP_N(type, p, 0x3e);
    gG3dGlobal.flags &= ~1;
    gG3dGlobal.flags &= ~2;
}
