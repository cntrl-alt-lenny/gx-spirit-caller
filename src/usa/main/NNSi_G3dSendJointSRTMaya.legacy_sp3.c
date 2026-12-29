#include "../game/model_commands.h"
#include <nnsys/g3d_ge.h>

#include "../game/library_objects.h"

typedef unsigned int u32;

void NNSi_G3dSendJointSRTMaya(G3dJointResult *p) {
    int need;
    char *b = (char *)p;
    u32 f;

    f = p->flags;
    need = 0;
    if (!(f & 4)) {
        need = 1;
    }
    if ((f & 0x20) && !(f & 8)) {
        if (need != 0) {
            NNS_G3dGeBufferOP_N(0x1c, b + 0x4c, 3);
            need = 0;
        }
        NNS_G3dGeBufferOP_N(0x1b, b + 0x10, 3);
    }
    if (!(p->flags & 2)) {
        if (need != 0) {
            NNS_G3dGeBufferOP_N(0x19, b + 0x28, 0xc);
        } else {
            NNS_G3dGeBufferOP_N(0x1a, b + 0x28, 9);
        }
    } else if (need != 0) {
        NNS_G3dGeBufferOP_N(0x1c, b + 0x4c, 3);
    }
    if (!(p->flags & 1)) {
        NNS_G3dGeBufferOP_N(0x1b, b + 4, 3);
    }
}
