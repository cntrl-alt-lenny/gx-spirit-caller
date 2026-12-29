#include "../game/model_commands.h"
#include <nnsys/g3d_ge.h>

#include "../game/library_objects.h"

typedef long long s64;

void NNSi_G3dSendJointSRTSi3d(G3dJointResult *p) {
    int v[3];
    int special = 0;
    int mask = p->flags & 0x18;

    if (mask == 0) {
        NNS_G3dGeBufferOP_N(0x1b, p->inverseParentScale, 3);
    }
    if (!(p->flags & 4)) {
        if (mask != 0) {
            special = 1;
        } else {
            v[0] = (int)(((s64)p->translation[0] * p->scaleFactor[0]) >> 12);
            v[1] = (int)(((s64)p->translation[1] * p->scaleFactor[1]) >> 12);
            v[2] = (int)(((s64)p->translation[2] * p->scaleFactor[2]) >> 12);
            NNS_G3dGeBufferOP_N(0x1c, v, 3);
        }
    }
    if (!(p->flags & 2)) {
        if (special) {
            NNS_G3dGeBufferOP_N(0x19, p->rotation, 0xc);
        } else {
            NNS_G3dGeBufferOP_N(0x1a, p->rotation, 9);
        }
    } else {
        if (special) {
            NNS_G3dGeBufferOP_N(0x1c, p->translation, 3);
        }
    }
    if (mask == 0) {
        NNS_G3dGeBufferOP_N(0x1b, p->scaleFactor, 3);
    }
    if (!(p->flags & 1)) {
        NNS_G3dGeBufferOP_N(0x1b, p->scale, 3);
    }
}
