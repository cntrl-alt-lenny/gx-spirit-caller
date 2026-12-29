#include "../game/model_commands.h"
#include <nnsys/g3d_ge.h>
#include "../game/library_objects.h"

typedef unsigned char u8;

void NNSi_G3dFuncSbc_MTX(G3dRenderState *o) {
    if (!(o->flags & 0x200) && (o->flags & 1)) {
        u8 st;
        int busy;
        int v;
        if (o->callback[G3D_SBC_MTX] != 0) {
            st = o->callbackTiming[G3D_SBC_MTX];
        } else {
            st = 0;
        }
        if (st == 1) {
            o->flags &= ~0x40;
            o->callback[G3D_SBC_MTX](o);
            if (o->callback[G3D_SBC_MTX] != 0) {
                st = o->callbackTiming[G3D_SBC_MTX];
            } else {
                st = 0;
            }
            busy = o->flags & 0x40;
        } else {
            busy = 0;
        }
        if (busy == 0) {
            v = o->pc[1];
            if (!(o->flags & 0x100)) {
                NNS_G3dGeBufferOP_N(0x14, &v, 1);
            }
        }
        if (st == 3) {
            o->flags &= ~0x40;
            o->callback[G3D_SBC_MTX](o);
        }
    }
    o->pc += 2;
}
