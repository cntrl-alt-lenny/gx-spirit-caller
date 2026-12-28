#include <nnsys/g3d_ge.h>
#include "../game/library_objects.h"

struct V3 {
    int x, y, z;
};

void NNSi_G3dFuncSbc_POSSCALE(G3dRenderState *o, int flag) {
    unsigned f = o->flags;

    if (!(f & 0x100) && !(f & 0x200)) {
        struct V3 v;

        if (flag == 0) {
            v.x = v.y = v.z = o->unke0;
        } else {
            v.x = v.y = v.z = o->unke4;
        }
        NNS_G3dGeBufferOP_N(0x1b, &v, 3);
    }
    o->pc += 1;
}
