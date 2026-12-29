#include "../game/model_commands.h"
#include "../game/model_resources.h"
#include "../game/library_objects.h"

typedef unsigned char u8;

void NNSi_G3dFuncSbc_CALLDL(G3dRenderState *c) {
    int st;
    int m;

    if (c->callback[G3D_SBC_CALLDL] != 0) {
        st = c->callbackTiming[G3D_SBC_CALLDL];
    } else {
        st = 0;
    }
    if (st == 1) {
        c->flags &= ~0x40;
        c->callback[G3D_SBC_CALLDL](c);
        if (c->callback[G3D_SBC_CALLDL] != 0) {
            st = c->callbackTiming[G3D_SBC_CALLDL];
        } else {
            st = 0;
        }
        m = c->flags & 0x40;
    } else {
        m = 0;
    }
    if (!(c->flags & 0x100) && m == 0) {
        u8 *p = c->pc;
        NNS_G3dGeSendDL(p + (p[1] | (p[2] << 8) | (p[3] << 16) | (p[4] << 24)),
                      p[5] | (p[6] << 8) | (p[7] << 16) | (p[8] << 24));
    }
    if (st == 3) {
        c->flags &= ~0x40;
        c->callback[G3D_SBC_CALLDL](c);
    }
    c->pc = c->pc + 9;
}
